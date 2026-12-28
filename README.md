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

## Building for this clock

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

FAQ:
- error during compiling. Error in timelib include:  ...::tm not found
  -> fix: Delete file: <project-fir>/.pio/libdeps/esp32dev/Time/Time.h
- .pio/libdeps/esp32dev/ESPAsyncUDP/src/AsyncUDP.cpp:5:28: fatal error: user_interface.h: No such file or directory
  -> fix: <project-dir>/.pio/libdeps/esp32dev/ESPAsyncUDP/src/AsyncUDP.cpp -> remove line '#include "user_interface.h"'