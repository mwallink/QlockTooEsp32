= Setup development environment =

* Install VSCode
TODO
 - PlatformIO extension
 - 

* Install Angular CLI
To install the Angular CLI, open a terminal window and run the following command:

npm install -g @angular/cli

*




## Wi-Fi credentials

To select a Wi-Fi network at build time, create the Git-ignored file
`include/wifipassword.h`:

```cpp
const char *ssid = "your-network";
const char *password = "your-password";
```

If the header is absent, the firmware tries the credentials already saved on
the ESP32. A device without saved credentials needs the header for its first
Wi-Fi setup.

FAQ:
- error during compiling. Error in timelib include:  ...::tm not found
  -> fix: Delete file: <project-fir>/.pio/libdeps/esp32dev/Time/Time.h
- .pio/libdeps/esp32dev/ESPAsyncUDP/src/AsyncUDP.cpp:5:28: fatal error: user_interface.h: No such file or directory
  -> fix: <project-dir>/.pio/libdeps/esp32dev/ESPAsyncUDP/src/AsyncUDP.cpp -> remove line '#include "user_interface.h"'