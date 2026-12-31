= Setup development environment =

* Install VSCode
TODO
 - PlatformIO extension
 - 

* Install Node.js (version in `.tool-versions`) to build the web portal in `qlocktoo-portal/`




## Wi-Fi credentials

To select a Wi-Fi network at build time, create the Git-ignored file
`include/wifipassword.h`:

```cpp
const char *ssid = "your-network";
const char *password = "your-password";
```

The header takes precedence over credentials configured through the web portal.
Without it, the firmware tries credentials stored by QlockToo or by the ESP32;
if it cannot connect, the setup access point becomes available.

## Building this clock

The `live-qlocktoo` and `usb-qlocktoo` environments target the 114-pixel
SK6812 layout on GPIO 25. Build the portal with `npm ci` and
`npm run build:prod` in `qlocktoo-portal` before building the filesystem image.
For these environments, select `RIGHT_TO_LEFT` (the default), `LEFT_TO_RIGHT`,
or `FREESTYLE_RICK` with `MATRIX_MODE` in `include/settings.h`. Coordinates are
1-based with their origin at the lower left; the left-to-right mapping corrects
duplicate indices in the old table. The other hardware environments retain
their own mappings.

**Do not OTA-upload this merged firmware to the existing installation without
checking the partition layout.** The upstream `partition_table.csv` changes
the application and filesystem partitions; the partition table itself is not
updated by an application-only OTA upload. Migrating may require USB flashing
and backing up existing data.

## Timer

The portal's Fun section contains a timer. Enter minutes and seconds (from
00:01 through 39:00), or use the 1-, 15-, or 39-minute buttons to start
immediately. The outer matrix LEDs show the full minutes still to come,
starting at the bottom left and continuing counterclockwise; the two central
digits count down the current minute. Choose their colors separately in the
timer form. Initially they use the clock's corner-minute and hour colors,
respectively; selections are not saved and apply when the timer is started.
At zero, `00` flashes ten times before the clock returns. Selecting another
function cancels the timer.

The timer can also be started with `POST /api/timer`, for example
`{"seconds":320,"minuteColor":{"h":0,"s":1,"v":0.5},"secondColor":{"h":0.5,"s":1,"v":0.5}}`.
The duration must be an integer from 1 to 2340 seconds. Both colors are
optional HSV objects with `h`, `s` and `v` values from 0 to 1; when omitted,
the clock's corner-minute and word colors are used for compatibility.
Invalid requests return HTTP 400.

## Marquee

The portal's Fun section has a Marquee form: enter up to 30 characters
(`a-z`, `0-9`, `;:)(-_=+!?<>@#$€&{}` and space), pick a color and a speed and
press Start. The text scrolls once from right to left in a
5×7 font (lowercase is shown as uppercase), after which the clock returns.
The same can be started with `POST /api/marquee`:

```json
{ "text": "HALLO :)", "color": { "h": 0.0, "s": 1.0, "v": 0.5 }, "speed": "slow" }
```

`speed` is `slow` (0.5 s per column) or `fast` (0.2 s per column); invalid
text is rejected with HTTP 400.

## Build and upload

The clock has two separately uploaded parts:

- **Firmware**: the C++ application in `src/` and `include/` (clock, animations,
  Wi-Fi, API).
- **Portal**: the web interface in `qlocktoo-portal/`. It is built with npm into
  `qlocktoo-portal/dist/qlocktoo-portal/` and uploaded to the SPIFFS filesystem.

Upload only the part that changed; when both changed, build the portal first,
then upload the firmware, then the portal. `uploadfs` uploads whatever is in the
`dist` folder, so always rebuild the portal before uploading it.

Run the commands from the repository root. On Windows (PowerShell), use the
PlatformIO executable directly:

```powershell
$pio = "$env:USERPROFILE\.platformio\penv\Scripts\pio.exe"
```

On macOS/Linux, use `pio` instead of `& $pio` in the commands below.

### Firmware

```powershell
& $pio run -e live-qlocktoo              # build only
& $pio run -e live-qlocktoo -t upload    # build and upload over Wi-Fi (OTA)
```

### Portal

```powershell
cd qlocktoo-portal
npm ci                 # first time or after dependency changes
npm run build:prod
cd ..
& $pio run -e live-qlocktoo -t uploadfs  # upload over Wi-Fi (OTA)
```

### USB

Use USB for the first installation or when the partition table changes.
Find the serial port, then use the `usb-qlocktoo` environment:

```powershell
& $pio device list
& $pio run -e usb-qlocktoo -t upload   --upload-port COM5
& $pio run -e usb-qlocktoo -t uploadfs --upload-port COM5
```

On macOS the port looks like `/dev/cu.usbserial-XXXX`. If the upload hangs at
`Connecting...`, hold the BOOT button on the ESP32.

### Wi-Fi (OTA) requirements

The `live-qlocktoo` environment uploads to the clock at `upload_port` and pins
the callback address with `--host_ip`/`--host_port` in `platformio.ini`.
ArduinoOTA first sends a UDP invitation to the clock on port 3232; the clock
then opens a TCP connection **back** to the computer on the host port (3233).
Make sure that:

- `--host_ip` is the IP address of the computer doing the upload;
- the computer's firewall allows inbound TCP on port 3233 from the clock;
- routers or VLAN rules allow TCP from the clock to the computer on port 3233.

If the upload stops at `Waiting for device...` followed by
`No response from device`, the clock accepted the update but could not connect
back; check the firewall and router rules.

FAQ:
- error during compiling. Error in timelib include:  ...::tm not found
  -> fix: Delete file: <project-fir>/.pio/libdeps/esp32dev/Time/Time.h
- .pio/libdeps/esp32dev/ESPAsyncUDP/src/AsyncUDP.cpp:5:28: fatal error: user_interface.h: No such file or directory
  -> fix: <project-dir>/.pio/libdeps/esp32dev/ESPAsyncUDP/src/AsyncUDP.cpp -> remove line '#include "user_interface.h"'