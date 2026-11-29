#include <unity.h>

#include <limits.h>

#include "util.h"

void setUp(void) {}
void tearDown(void) {}

static void test_getelapsed_returns_difference(void) {
    fake_millis = 1000;
    TEST_ASSERT_EQUAL_UINT32(250, getElapsed(750));
}

static void test_getelapsed_returns_zero_for_now(void) {
    fake_millis = 4711;
    TEST_ASSERT_EQUAL_UINT32(0, getElapsed(fake_millis));
}

/**
 * millis() wraps after about 49 days on the ESP32. The unsigned subtraction has
 * to keep working across that point. ULONG_MAX rather than a fixed constant,
 * because unsigned long is 32 bit there and 64 bit on the test host.
*/
static void test_getelapsed_survives_millis_wraparound(void) {
    fake_millis = 5;
    TEST_ASSERT_EQUAL_UINT32(10, getElapsed(ULONG_MAX - 4));
}

#define SLICE     25
#define TIMEOUT   1000
#define CAPACITY  4
#define PACKETS   40

static volatile uint32_t progress = 0;
static int progressedCalls = 0;

static void countProgressed(void) {
    progressedCalls++;
}

static bool succeedAtOnce(void *context) {
    return true;
}

static bool blockForASlice(void *context) {
    fake_millis += SLICE;
    return false;
}

static void test_retry_returns_at_once_when_the_attempt_succeeds(void) {
    fake_millis = 1000;
    progressedCalls = 0;
    TEST_ASSERT_TRUE(retryWhileProgressing(succeedAtOnce, NULL, &progress, TIMEOUT, countProgressed));
    TEST_ASSERT_EQUAL_UINT32(1000, fake_millis);
    TEST_ASSERT_EQUAL_INT(0, progressedCalls);
}

static void test_retry_gives_up_after_the_timeout_without_progress(void) {
    fake_millis = 1000;
    progressedCalls = 0;
    TEST_ASSERT_FALSE(retryWhileProgressing(blockForASlice, NULL, &progress, TIMEOUT, countProgressed));
    TEST_ASSERT_EQUAL_UINT32(1000 + TIMEOUT, fake_millis);
    TEST_ASSERT_EQUAL_INT(0, progressedCalls);
}

/**
 * a bounded queue between a producer at full rate and a consumer, as in front of esp_spp_write.
 * every failed attempt blocks for a slice, meanwhile the consumer takes a packet or the stage
 * behind it reports progress. during the stall the whole chain stands still
*/
typedef struct {
    int slots[CAPACITY];
    size_t head;
    size_t count;
    int pending;
    unsigned long takeEvery;
    unsigned long tickEvery;
    unsigned long nextTake;
    unsigned long nextTick;
    unsigned long stallFrom;
    unsigned long stallUntil;
    int received[PACKETS];
    size_t receivedCount;
} chain_t;

static bool pushIntoChain(void *context) {
    chain_t *chain = (chain_t *)context;
    if (chain->count < CAPACITY) {
        chain->slots[(chain->head + chain->count++) % CAPACITY] = chain->pending;
        return true;
    }

    fake_millis += SLICE;
    if (fake_millis >= chain->stallFrom && fake_millis < chain->stallUntil) return false;

    if (chain->tickEvery && fake_millis >= chain->nextTick) {
        chain->nextTick = fake_millis + chain->tickEvery;
        progress++;
    }

    if (fake_millis >= chain->nextTake) {
        chain->nextTake = fake_millis + chain->takeEvery;
        chain->received[chain->receivedCount++] = chain->slots[chain->head];
        chain->head = (chain->head + 1) % CAPACITY;
        chain->count--;
        progress++;
    }

    return false;
}

static size_t runChain(chain_t *chain) {
    size_t dropped = 0;
    for (int i = 0; i < PACKETS; i++) {
        chain->pending = i;
        if (!retryWhileProgressing(pushIntoChain, chain, &progress, TIMEOUT, countProgressed)) dropped++;
    }

    while (chain->count > 0) {
        chain->received[chain->receivedCount++] = chain->slots[chain->head];
        chain->head = (chain->head + 1) % CAPACITY;
        chain->count--;
    }

    return dropped;
}

static void assertInOrder(const chain_t *chain) {
    for (size_t i = 1; i < chain->receivedCount; i++) {
        TEST_ASSERT_TRUE(chain->received[i - 1] < chain->received[i]);
    }
}

static void test_chain_stays_lossless_while_the_consumer_pauses_below_the_timeout(void) {
    fake_millis = 1000;
    progressedCalls = 0;
    chain_t chain = {};
    chain.takeEvery = 50;
    chain.nextTake = fake_millis;
    chain.stallFrom = 1500;
    chain.stallUntil = 1500 + TIMEOUT - 100;

    TEST_ASSERT_EQUAL_UINT32(0, runChain(&chain));
    TEST_ASSERT_EQUAL_UINT32(PACKETS, chain.receivedCount);
    assertInOrder(&chain);
    TEST_ASSERT_TRUE(fake_millis > chain.stallUntil);
}

static void test_chain_drops_once_the_consumer_stalls_beyond_the_timeout(void) {
    fake_millis = 1000;
    progressedCalls = 0;
    chain_t chain = {};
    chain.takeEvery = 50;
    chain.nextTake = fake_millis;
    chain.stallFrom = 1500;
    chain.stallUntil = 1500 + TIMEOUT + 500;

    size_t dropped = runChain(&chain);
    TEST_ASSERT_TRUE(dropped > 0);
    TEST_ASSERT_EQUAL_UINT32(PACKETS, chain.receivedCount + dropped);
    assertInOrder(&chain);
}

/**
 * the tcp stage waits on a parse task that itself waits inside BluetoothSpp::write,
 * so its own queue frees up rarely while the spp stage keeps moving
*/
static void test_chain_keeps_waiting_while_a_later_stage_progresses(void) {
    fake_millis = 1000;
    progressedCalls = 0;
    chain_t chain = {};
    chain.takeEvery = TIMEOUT + 500;
    chain.tickEvery = 100;
    chain.nextTake = fake_millis;
    chain.nextTick = fake_millis;

    TEST_ASSERT_EQUAL_UINT32(0, runChain(&chain));
    TEST_ASSERT_EQUAL_UINT32(PACKETS, chain.receivedCount);
    assertInOrder(&chain);
    TEST_ASSERT_TRUE(progressedCalls > 0);
}

int main(int, char**) {
    UNITY_BEGIN();
    RUN_TEST(test_getelapsed_returns_difference);
    RUN_TEST(test_getelapsed_returns_zero_for_now);
    RUN_TEST(test_getelapsed_survives_millis_wraparound);
    RUN_TEST(test_retry_returns_at_once_when_the_attempt_succeeds);
    RUN_TEST(test_retry_gives_up_after_the_timeout_without_progress);
    RUN_TEST(test_chain_stays_lossless_while_the_consumer_pauses_below_the_timeout);
    RUN_TEST(test_chain_drops_once_the_consumer_stalls_beyond_the_timeout);
    RUN_TEST(test_chain_keeps_waiting_while_a_later_stage_progresses);
    return UNITY_END();
}
