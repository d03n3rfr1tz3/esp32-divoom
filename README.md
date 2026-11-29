# esp32-divoom
[![Compile Project](https://github.com/d03n3rfr1tz3/esp32-divoom/actions/workflows/build.yml/badge.svg)](https://github.com/d03n3rfr1tz3/esp32-divoom/actions/workflows/build.yml)
[![Test Suite](https://github.com/d03n3rfr1tz3/esp32-divoom/actions/workflows/test.yml/badge.svg)](https://github.com/d03n3rfr1tz3/esp32-divoom/actions/workflows/test.yml)
[![Deploy Web Flasher](https://github.com/d03n3rfr1tz3/esp32-divoom/actions/workflows/pages.yml/badge.svg)](https://github.com/d03n3rfr1tz3/esp32-divoom/actions/workflows/pages.yml)
[![GitHub Release](https://img.shields.io/github/v/release/d03n3rfr1tz3/esp32-divoom?include_prereleases)](https://github.com/d03n3rfr1tz3/esp32-divoom/releases/latest)

**Divoom Proxy for ESP32**

Allows you to send commands to your Divoom device through various protocols. It works as a companion for my [Home Assistant integration](https://github.com/d03n3rfr1tz3/hass-divoom),
but you can also use it as standalone communicator for your Divoom devices. It comes in two [variants](#esphome-or-platformio), as an ESPHome component or as a standalone firmware.
Currently the following input protocols are implemented. You can find more information in the documentation below.

* **Serial**
* **TCP**
* **MQTT**

## Table of Contents
  * [Requirements](#requirements)
  * [ESPHome or PlatformIO](#esphome-or-platformio)
  * [Installation](#installation)
    + [ESPHome Installation](#esphome-installation)
    + [PlatformIO Easy Installation](#platformio-easy-installation)
    + [PlatformIO Manual Installation](#platformio-manual-installation)
  * [Configuration](#configuration)
    + [ESPHome Configuration](#esphome-configuration)
    + [PlatformIO Easy Configuration](#platformio-easy-configuration)
    + [PlatformIO Manual Configuration](#platformio-manual-configuration)
  * [Usage](#usage)
    + [Serial](#serial)
    + [TCP](#tcp)
    + [MQTT](#mqtt)
    + [MODE Commands](#mode-commands)
      - [MODE alarm](#mode-alarm)
      - [MODE brightness](#mode-brightness)
      - [MODE clock](#mode-clock)
      - [MODE countdown](#mode-countdown)
      - [MODE datetime](#mode-datetime)
      - [MODE design](#mode-design)
      - [MODE effects](#mode-effects)
      - [MODE game](#mode-game)
      - [MODE gamecontrol](#mode-gamecontrol)
      - [MODE keyboard](#mode-keyboard)
      - [MODE light](#mode-light)
      - [MODE lyrics](#mode-lyrics)
      - [MODE memorial](#mode-memorial)
      - [MODE noise](#mode-noise)
      - [MODE playstate](#mode-playstate)
      - [MODE radio](#mode-radio)
      - [MODE scoreboard](#mode-scoreboard)
      - [MODE sleep](#mode-sleep)
      - [MODE timer](#mode-timer)
      - [MODE visualization](#mode-visualization)
      - [MODE volume](#mode-volume)
      - [MODE weather](#mode-weather)
  * [Troubleshooting](#troubleshooting)
    + [Cannot connect](#cannot-connect)
    + [GIF does not work](#gif-does-not-work)
  * [Development](#development)
    + [Running Tests](#running-tests)

## Requirements

This firmware obviously needs an ESP32. Other than that, not much is needed, as the ESP32 already brings WiFi and Bluetooth with it.

## ESPHome or PlatformIO

The very same code comes in two variants: as a component for your own [ESPHome](https://esphome.io/) configuration or as a standalone firmware built with PlatformIO. They
share their core, so every protocol and command documented below behaves the same on both. What differs is how the firmware gets onto your ESP32 and where its configuration
comes from.

| | ESPHome | PlatformIO |
|---|---|---|
| Installation | over USB once, from the ESPHome dashboard | over USB, with the Web Flasher or VS Code |
| Updates | over the air | over USB again |
| Configuration | in your YAML, so a change means a rebuild | in the `nvs` partition, so a change needs neither toolchain nor rebuild |
| WiFi and MQTT | the ESPHome blocks you already have | configured in this firmware itself |
| Protocols | TCP and MQTT | TCP, MQTT and Serial |

If you already run an ESPHome dashboard, the ESPHome variant fits right into it and updates over the air after the first installation. If you do not, the
PlatformIO variant needs nothing besides a browser.

Both are described side by side below, so just follow the sections of the variant you picked.

## Installation

### ESPHome Installation

Add the repository as an external component and configure the `divoom` block. A complete example is in [esphome-example.yaml](esphome-example.yaml):

```yaml
external_components:
  - source: github://d03n3rfr1tz3/esp32-divoom
    components: [divoom]

esp32:
  board: esp32dev
  framework:
    type: arduino

divoom:
  bluetooth_name: divoom-proxy
```

Bluetooth Classic only exists on the classic ESP32, so the `esp32dev` board and the `arduino` framework are required. The component also refuses to build
together with `esp32_ble`, `esp32_ble_tracker`, `esp32_improv` or `bluetooth_proxy`, because BLE and Bluetooth Classic do not coexist here.

Without a `ref`, the source follows the default branch and every build silently picks up its current state. Append the tag of a
[release](https://github.com/d03n3rfr1tz3/esp32-divoom/releases) instead, if you want to decide yourself when to update:
`source: github://d03n3rfr1tz3/esp32-divoom@v2.0.0`.

The build fits the default partition table with room for the usual two OTA slots, so no custom `partitions:` are needed. Only the first installation goes over USB, every
update after that over the air. Coming from the PlatformIO firmware, that first installation has to be a full flash including bootloader and partition table, since the two
layouts differ.

### PlatformIO Easy Installation

The [Web Flasher](https://d03n3rfr1tz3.github.io/esp32-divoom/) installs the firmware of the latest release right from your browser, together with your WiFi and MQTT
configuration. It needs a browser that speaks Web Serial, so Chrome, Edge or Opera on a desktop. Firefox and Safari cannot talk to serial devices at all.

* Open the [Web Flasher](https://d03n3rfr1tz3.github.io/esp32-divoom/)
* Fill in your values. Everything you enter stays in your browser and nothing is uploaded anywhere.
* Connect your ESP32 with a working USB Data Cable
* Press `Install firmware and configuration` and pick the serial port of your ESP32
* ...
* Profit

### PlatformIO Manual Installation

This firmware is a PlatformIO project. If you want to build it yourself, download the source code and build and upload it to an ESP32 via VS Code.

* Download the repository. If you know git, a clone is fine. If not, just download https://github.com/d03n3rfr1tz3/esp32-divoom/archive/main.zip to get the most recent code in a ZIP file.
* Copy the corresponding content of the ZIP file into a directory of your choice
* Open the directory with PlatformIO via VS Code
* Connect your ESP32 with a working USB Data Cable
* Press `Upload` in the PlatformIO Project Tasks
* ...
* Profit

## Configuration

### ESPHome Configuration

Everything is configured in your YAML at build time. The `nvs` partition and the [PlatformIO Easy Configuration](#platformio-easy-configuration) are not
involved, so every change means a new build, which the ESPHome dashboard installs over the air.

WiFi, MQTT broker and device name come from the ESPHome blocks you already have, the rest from the `divoom` block:

| Option | Default | Description |
|---|---|---|
| `bluetooth_name` | `esphome: name:` | the name the ESP32 advertises via Bluetooth |
| `bluetooth_pin` | | the pairing password of your Divoom device, if it has one |
| `bluetooth_retry` | `3` | how often a Bluetooth connection is retried |
| `bluetooth_filter` | `true` | only advertise Divoom devices instead of everything |
| `tcp_port` | `7777` | the port the TCP input listens on |
| `tcp_max_clients` | `3` | how many TCP clients are accepted at once |
| `mqtt_topic` | `divoom/%s` | the topic pattern, needs exactly one `%s` |
| `status_led` | `LED_BUILTIN` | the GPIO of the status LED |

The `mqtt:` block is optional. Without it the device is reachable over TCP only, which is enough for the
[Home Assistant integration](https://github.com/d03n3rfr1tz3/hass-divoom). With it, the MQTT input works exactly as documented below. One detail needs your attention:
ESPHome sets the last will globally, so put it into the `mqtt:` block yourself, otherwise the availability topic stays `online` after a crash.

```yaml
mqtt:
  broker: 192.168.1.10
  will_message:
    topic: divoom/proxy
    payload: offline
```

The component warns during validation when that does not match your `mqtt_topic`.

WiFi, mDNS and the MQTT connection belong to ESPHome. The zeroconf service `_divoom_esp32._tcp` is still registered on top of its mDNS responder, so the auto discovery of
the Home Assistant integration keeps working.

### PlatformIO Easy Configuration

The [Web Flasher](https://d03n3rfr1tz3.github.io/esp32-divoom/) writes your values into the `nvs` partition of the ESP32, so changing them needs neither a toolchain
nor a rebuild. The same form covers both situations:

* On a new device press `Install firmware and configuration`. That writes firmware and configuration in one go.
* On a device that already runs this firmware press `Update configuration only`. That keeps the firmware and rewrites just your values. The dialog offers to erase the device
  first, leave that checkbox empty.

Without a Web Serial browser you can still use the form. `Download configuration image` gives you the same image as a file, which you can write yourself:

```
esptool.py write_flash 0x9000 nvs.bin
```

If you want to build that image yourself, for example with `esp-idf-nvs-partition-gen`, the values live in the NVS namespace `divoom` and replace these defaults:

| Key | Type | Replaces |
|---|---|---|
| `wifi_ssid1` / `wifi_pass1` | str | `WIFISSID1` / `WIFIPASS1` |
| `wifi_ssid2` / `wifi_pass2` | str | `WIFISSID2` / `WIFIPASS2` |
| `wifi_name` | str | `WIFI_NAME` |
| `wifi_power` | u16 | `WIFI_POWER`, the transmit power in 0.25 dBm steps (`60` = 15 dBm, `78` = 19.5 dBm) |
| `bt_name` | str | `BLUETOOTH_NAME` |
| `bt_pin` | str | `BLUETOOTH_PIN` |
| `mqtt_host` | str | `MQTT_HOST` |
| `mqtt_port` | u16 | `MQTT_PORT` |
| `mqtt_user` / `mqtt_pass` | str | `MQTT_USER` / `MQTT_PASS` |
| `mqtt_client` | str | `MQTT_CLIENT` |
| `mqtt_topic` | str | `MQTT_TOPIC` |

Every key you leave out keeps the value the firmware was built with. Two of them are checked on boot and silently fall back to that value if they do not fit: `wifi_name` has
to be a hostname (letters, digits and dashes, 1 to 31 characters, no dash at the start or end) and `mqtt_topic` has to contain exactly one `%s` and stay below 41 characters.

### PlatformIO Manual Configuration

If you build the firmware yourself, you can also configure it directly in your own `config_local.h` before flashing.

The default configuration `components/divoom/config.h` has a lot of empty values you very likely want to fill. To not run into problems with later updates,
I recommend creating a `src/config_local.h` with your own values. It belongs in `src`, because it configures the PlatformIO build alone. Here is an example:

```
#ifndef _CONFIG_LOCAL_H
    #define _CONFIG_LOCAL_H
    
    #undef WIFISSID1
    #undef WIFIPASS1
    #define WIFISSID1        "My WiFi 1"
    #define WIFIPASS1        "MySuperSecretPassword1"

    #undef WIFISSID2
    #undef WIFIPASS2
    #define WIFISSID2        "My WiFi 2"
    #define WIFIPASS2        "MySuperSecretPassword2"

    #undef MQTT_HOST
    #undef MQTT_USER
    #undef MQTT_PASS
    #define MQTT_HOST        "192.168.0.2"
    #define MQTT_USER        "mqtt"
    #define MQTT_PASS        "MySecretPassword"
#endif
```

Notice the undefining of each value before defining it with my own value. That way you don't get ugly warnings from the compiler later. 😉

Both ways can be combined: a value stored in the `nvs` partition wins over `config_local.h`, and every field you leave empty in the Web Flasher keeps the value from your
`config_local.h`.

A few settings are still compile time only and therefore not part of the Web Flasher: `LED_BUILTIN`, `BLUETOOTH_FILTER`, `BLUETOOTH_RETRY`, `WIFI_RETRY`, `TCP_PORT`,
`TCP_MAX`, `SERIAL_OUT_RX` and `SERIAL_OUT_TX`. In the [ESPHome](#esphome-configuration) variant most of them are configurable in the YAML instead.

## Usage

### Serial

You can control your Divoom devices via Serial. This one is exclusive to the PlatformIO variant, because in the ESPHome variant the serial port belongs to its own logging.
Obviously this is more for debugging purposes, but might also be helpful for a quick test. If you press `Monitor` in the PlatformIO Project Tasks, you can
send some commands directly to your ESP32. Just prepare them in Notepad and then copy them into the Terminal (you will not see what you typed/copied) and press Enter. Depending on the actual command,
the ESP32 will then send commands to your Divoom device and also give you some information back. Sent and received packets only show up after `LOG ON`. Here are some examples:

This command connects to your Divoom device with the MAC address `01:12:23:45:56:67`. Without a port, the Bluetooth channel is looked up from the device. The second one
connects on port `1` instead.
````
CONNECT 01:12:23:45:56:67
CONNECT 01:12:23:45:56:67 1
````

This command sends raw bytes to your connected Divoom device. The raw bytes represent the `brightness` command. The first one sets the brightness to 50% and the second one to 100%.
````
SEND 01 04 00 74 32 AA 00 02
SEND 01 04 00 74 64 DC 00 02
````

This command disconnects from your Divoom device.
````
DISCONNECT 01:12:23:45:56:67
````

This command switches the output of sent and received packets on or off. It is off after every restart, because the output can slow down the Bluetooth connection.
````
LOG ON
LOG OFF
````

This command sets the brightness to 100% of your connected Divoom device. As you can see, this is a more human readable format. You can find a full list of MODE commands here: [MODE commands](#mode-commands)
````
MODE brightness 100
````

### TCP

You can also control your Divoom devices via TCP. Obviously that is not really meant for user interaction, but for actual communication on a lower level. The most used case for TCP is my own
[Home Assistant integration](https://github.com/d03n3rfr1tz3/hass-divoom), which uses this ESP32 firmware as a Bluetooth Proxy. But maybe you want to develop your own application based on this,
so here are some examples:

This connects to your Divoom device with the MAC address `01:12:23:45:56:67`. The packet starts with a single byte `0x69` hinting this is a connect packet, followed
by the MAC address also in raw bytes as well as the optional port number. Without a port, the Bluetooth channel is looked up from the device. The second one connects on port `1` instead.
The third one looks up the Bluetooth channel too, but falls back to port `2` if the lookup fails. Port `0` stands for the lookup and is followed by the fallback port. Without it, port `1` is the fallback.
````
69011223455667
6901122345566701
690112234556670002
````

This sends raw bytes to your connected Divoom device. The raw bytes represent the `brightness` command. Typical for the Divoom protocol, the packet starts with `0x01` and ends with `0x02`.
The first packet sets the brightness to 50% and the second one to 100%.
````
0104007432AA0002
0104007464DC0002
````

This disconnects from your Divoom device. The packet starts with a single byte `0x96` hinting this is a disconnect packet, followed by the MAC address also in raw bytes.
Once the disconnect is done, the answer is a single byte `0x96`.
````
96011223455667
````

### MQTT

You can also control your Divoom devices via MQTT as well as getting a few states. This is the variant you probably will use, when you are going for the standalone mode. The actual commands are similar to the Serial input. Additionally the general state will be published to `MQTT_TOPIC/proxy`, the bluetooth connection state to `MQTT_TOPIC/bluetooth` and advertised bluetooth devices to `MQTT_TOPIC/advertise/[MAC]` while `[MAC]` stands for the actual MAC address like `01:12:23:45:56:67`.

Commands should be sent to the topic `MQTT_TOPIC/command`. `MQTT_TOPIC/command` stands for your topic pattern with `command` in place of its `%s`. The default `divoom/%s` makes the command topic `divoom/command`.

This command connects to your Divoom device with the MAC address `01:12:23:45:56:67`. Without a port, the Bluetooth channel is looked up from the device. The second one
connects on port `1` instead.
````
CONNECT 01:12:23:45:56:67
CONNECT 01:12:23:45:56:67 1
````

This command sends raw bytes to your connected Divoom device. The raw bytes represent the `brightness` command. The first one sets the brightness to 50% and the second one to 100%.
````
SEND 01 04 00 74 32 AA 00 02
SEND 01 04 00 74 64 DC 00 02
````

This command disconnects from your Divoom device.
````
DISCONNECT 01:12:23:45:56:67
````

This command sets the brightness to 100% of your connected Divoom device. As you can see, this is a more human readable format. You can find a full list of MODE commands here: [MODE commands](#mode-commands)
````
MODE brightness 100
````

### MODE Commands

Here you can find a full list of MODE commands that are supported as well as some descriptions and examples. If you are coming from my
[Home Assistant integration](https://github.com/d03n3rfr1tz3/hass-divoom), you probably will notice a few similarities.

#### MODE alarm
Sets an alarm. You might have to experiment with the options your Divoom device supports and what it actually changes. Unsupported values will be ignored or if possible directly zeroed by this component, to prevent strange behavior.

`MODE alarm [number] [time] [weekdays] [alarmmode] [triggermode] [frequency] [volume]`
| Parameter | Description |
| ---       | ---         |
| `number`  | The concrete slot for the alarm. For the actual amount of slots you might have to look into the phone app. |
| `time`    | The concrete time for when the alarm should happen in the format `hh:mm`. |
| `weekdays` | The list of `0` and `1` for each weekday starting with sunday. Example: `1000001` for weekend only alarm. |
| `alarmmode` | The alarm mode. Look into your phone app for what is supported by your Divoom device. |
| `triggermode` | The trigger mode. Look into your phone app for what is supported by your Divoom device. |
| `frequency` | The radio frequency to set. |
| `volume`  | The volume of the alarm. |

```
MODE alarm 1 07:30 0111110 0 0 85.1 100
```

#### MODE brightness
Sets the brightness.

`MODE brightness [value]`
| Parameter | Description |
| ---       | ---         |
| `value`   | The brightness value between 0 and 100. |

```
MODE brightness 100
```

#### MODE clock
Shows the clock channel.

`MODE clock [clock] [twentyfour] [weather] [temp] [calendar] [color] [hot]`
| Parameter | Description |
| ---       | ---         |
| `clock`   | The style of the clock. Accepts a number between 0 and 9. <br/> `0` = Fullscreen, `1` = Rainbow, `2` = Boxed, `3` = Analog square, <br/> `4` = Fullscreen negative, `5` = Analog round, `6` = Widescreen |
| `twentyfour` | Changes between 12h or 24h format. <br/> `0` = 12h, `1` = 24h. Doesn't actually change the current time. |
| `weather` | Activates or deactivates showing the weather with `0` or `1`. |
| `temp`    | Activates or deactivates showing the temperature with `0` or `1`. |
| `calendar` | Activates or deactivates showing the calendar date with `0` or `1`. |
| `color`   | The color of the clock in the typical RGB HEX format. Example: `FF0000` for red. |
| `hot`     | Activates or deactivates showing the slideshow of the best images with `0` or `1`, which is right next to the other boolean-like buttons in the app, but a completely separate command in the protocol |

```
MODE clock 1 1 1 1 1 FF0000 1
```

#### MODE countdown
Shows the countdown tool.

`MODE countdown [value] [countdown]`
| Parameter | Description |
| ---       | ---         |
| `value`   | Controls the start/stop state. <br/> `0` = stop, `1` = start |
| `countdown` | The concrete countdown in the format `mm:ss`. |

```
MODE countdown 1 02:30
```

#### MODE datetime
Sets the datetime.

`MODE datetime [date] [time]`
| Parameter | Description |
| ---       | ---         |
| `date`    | The date in typical ISO format. |
| `time`    | The time in typical ISO format. |

```
MODE datetime 2020-12-24 20:15:00
```

#### MODE design
Shows the design channel.

`MODE design [value]`
| Parameter | Description |
| ---       | ---         |
| `value`   | The number of the concrete design. Ranging from 0-2 you can specify the design 1-3. |

```
MODE design 0
```

#### MODE effects
Shows the effects channel.

`MODE effects [value]`
| Parameter | Description |
| ---       | ---         |
| `value`   | The number of the concrete effect. Might differ for some Divoom devices. Look into your phone app and count them. |

```
MODE effects 1
```

#### MODE game
Shows a game. It is theoretically possible to open games, that are not shown in your phone app, but they might not work very well.

`MODE game [value]`
| Parameter | Description |
| ---       | ---         |
| `value` | The number of the concrete game. Depending on your device you may have a different number of games. Look into your phone app and count them. |

```
MODE game 1
```

#### MODE gamecontrol
Sends controlling commands to the currently open game.

`MODE gamecontrol [value]`
| Parameter | Description |
| ---       | ---         |
| `value` | `0` = go, <br/> `1` = left, <br/> `2` = right, <br/> `3` = up, <br/> `4` = bottom, <br/> `5` = ok |

```
MODE gamecontrol 0
```

#### MODE keyboard
Controls the keyboard LEDs specifically on the Ditoo.

`MODE keyboard [value]`
| Parameter | Description |
| ---       | ---         |
| `value`   | `0` = toggle keyboard light on/off, `1` = switch to next effect, `-1` = switch to previous effect |

```
MODE keyboard 0
```

#### MODE light
Shows the light channel.

`MODE light [brightness] [color] [power]`
| Parameter | Description |
| ---       | ---         |
| `brightness` | The brightness value between 0 and 100. |
| `color`   | The color of the light in the typical RGB HEX format. Example: `FF0000` for red. |
| `power`   | Activates or deactivates powering the LED panel. |

```
MODE light 100 FF0000 1
```

#### MODE lyrics
Shows the lyrics channel. Might not be supported by every Divoom device.

`MODE lyrics`
| Parameter | Description |
| ---       | ---         |

```
MODE lyrics
```

#### MODE memorial
Sets a memorial (reminder).

`MODE memorial [number] [date] [time] [text]`
| Parameter | Description |
| ---       | ---         |
| `number`  | The concrete slot for the memorial. For the actual amount of slots you might have to look into the phone app. |
| `date`    | The date in typical ISO format. The year will be ignored. |
| `time`    | The time in typical ISO format. The seconds will be ignored. |
| `text`    | Specifies the name of your memorial, as it will appear in the phone app (default: ESP32). Limited to 16 characters. |

```
MODE memorial 1 2020-12-31 23:59:59 Happy New Year!
```

#### MODE noise
Shows the noise meter.

`MODE noise [value]`
| Parameter | Description |
| ---       | ---         |
| `value`   | Controls the start/stop state. <br/> `0` = stop, `1` = start |

```
MODE noise 1
```

#### MODE playstate
Sets the playstate for the currently played music. Only supported by Divoom devices with audio features.

`MODE playstate [value]`
| Parameter | Description |
| ---       | ---         |
| `value`   | `0` = pause, `1` = play |

```
MODE playstate 0
```

#### MODE radio
Shows and plays the radio channel. Only supported by Divoom devices with the radio feature.

`MODE radio [value] [frequency]`
| Parameter | Description |
| ---       | ---         |
| `value` | Controls the on/off state. <br/> `0` = off, `1` = on |
| `frequency` | The radio frequency to set. |

```
MODE radio 1 85.1
```

#### MODE scoreboard
Shows the scoreboard channel or tool.

`MODE scoreboard [version] [player1] [player2]`
| Parameter | Description |
| ---       | ---         |
| `version` | The version to use. Depending on the age of your Divoom device, you might have to use `0` or `1`. If you used `0` and it opens the lyrics channel, you need to use `1`. <br/> `0` = Opens the scoreboard channel. `1` = Opens the scoreboard tool. |
| `player1` | The score of player one to show. |
| `player2` | The score of player two to show. |

```
MODE scoreboard 0 1 2
```

#### MODE sleep
Shows the sleep mode, which plays soothing sounds, optionally with a timer and light.

| Parameter    | Description |
| ---          | ---         |
| `value`      | Controls the start/stop state. <br/> `0` = stop, `1` = start |
| `time`       | The time in minutes after which to stop the sleep mode. |
| `sleepmode`  | The sound effect to play. Check in the app how many options are available. Accepts a number. |
| `frequency`  | The radio frequency to set. |
| `volume`     | The volume value between 0 and 100. |
| `color`      | The color of the display in the typical RGB HEX format. Example: `FF0000` for red. |
| `brightness` | The brightness value between 0 and 100. |

```
MODE sleep 1 30 4 85.1 100 FF0000 100
```

#### MODE timer
Shows the timer tool.

`MODE timer [value]`
| Parameter | Description |
| ---       | ---         |
| `value`   | Controls the start/stop state. <br/> `0` = stop, `1` = start |

```
MODE timer 1
```

#### MODE visualization
Shows the visualization channel.

`MODE visualization [value]`
| Parameter | Description |
| ---       | ---         |
| `value`   | The number of the concrete visualization. Might differ for some Divoom devices. Look into your phone app and count them. |

```
MODE visualization 1
```

#### MODE volume
Sets the volume. Only supported by Divoom devices with audio features.

`MODE volume [value]`
| Parameter | Description |
| ---       | ---         |
| `value`   | The volume value between 0 and 100. |

```
MODE volume 100
```

#### MODE weather
Sets the weather.

`MODE weather [temperature] [weather]`
| Parameter | Description |
| ---       | ---         |
| `temperature` | The temperature in degree including the temperature type for celsius or fahrenheit. |
| `weather` | `1` = clear, `3` = cloudy sky, `5` = thunderstorm, `6` = rain, `8` = snow, `9` = fog |

```
MODE weather 25°C 1
```

## Troubleshooting
### Cannot connect
Make sure, that your Phone is not currently connected to your Divoom device, because some don't allow that many connections.

If it seems to connect, but loses connection the moment you use any mode, you might have chosen the wrong port. Try to connect without a port first. If you set a
fixed port: On Pixoo and other non-audio devices, it's typically port `1`. But on audio devices, like the Timoo, Tivoo or Ditoo, it might be port `2`. Timebox Mini is also a special case with its port `4`.

If the connection keeps failing on every port, your device was probably set up with "Connect with password" in the Divoom app. Either switch that off
in the app or set the same password as `bt_pin` in the Web Flasher, `BLUETOOTH_PIN` in your `config_local.h` or `bluetooth_pin` in ESPHome.

### Joins the network but cannot be reached

The firmware lowers the WiFi transmit power to 15 dBm after joining. With a weak signal the ESP32 then reports an IP address, but nothing reaches it and it keeps restarting.
Raise `wifi_power` in the Web Flasher (or `WIFI_POWER` in your `config_local.h`) to `78` for 19.5 dBm. In ESPHome the WiFi belongs to ESPHome, so use its `output_power` option instead.

### GIF does not work

The most common problem is, that the GIF does not have the correct size or format. The Divoom devices (and to some extent my code) are nitpicky in that case. Strangely enough the Divoom app lets you download GIFs, but these are typically in the size of 320x320 and not fitting your device.
Your GIF needs to be exactly the size of your Divoom screen (*16x16* in case of a Pixoo or similar sized device), *non-interlaced* and with a *global color palette*.

I can recommend resizing and converting your GIFs with GIMP. Of course other software might also work, depending on the export/format options. When resizing a GIF downloaded from the Divoom app with GIMP, you better choose no interpolation to not blur your GIF. When exporting with GIMP, make sure to mark the animation checkbox and don't mark the interlace checkbox. For a few more details and an example look into the following comment: https://github.com/d03n3rfr1tz3/hass-divoom/issues/19#issuecomment-1982059358

## Development
### Running Tests
The test suite runs entirely on your computer. No ESP32, no Divoom device and no Bluetooth is involved. Open a terminal in the repository's root folder and run:

```
pio test -e native
```

Make sure to pass `-e native`. Without it, `pio test` builds against `esp32dev` and then waits for a board to be connected. You also need a host C++ compiler
(`g++`, or MinGW-w64 on Windows). The ESP32 cross compiler that PlatformIO installs for you does not cover this, since the tests are compiled for your machine.

Most of the tests compare the bytes generated for a MODE command against a recorded copy in `test/goldens`. These files freeze the wire protocol byte for byte,
so a red golden test means the generated bytes changed. Find out why first. If the change was intended, record the files again and review their diff as part of your commit:

```
pio test -e record
```

Adding a new MODE command to the coverage takes a single entry in `test/cases.h`. Running `pio test -e record` afterwards creates its golden file.

The remaining tests cover the helpers in `components/divoom/util.cpp` and the value checks in `components/divoom/validate.h`, which decide whether a configuration value from the `nvs` partition is
accepted or replaced by the default.

The NVS encoder of the Web Flasher has its own suite, because it has to produce the exact same bytes as Espressif's own generator. It compares both images byte for byte and
needs Python and Node instead of a C++ compiler:

```
pip install esp-idf-nvs-partition-gen==0.3.0
python test/web/generate_fixtures.py
node --test test/web/nvs.test.mjs
```

The reference images land in `test/web/fixtures` and are not part of the repository. Both suites also run in GitHub Actions.
