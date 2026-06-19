# Simple driver

A simple WDM driver that only responds to read/write via `\\.\MyDriver1` (creative name). Comes with usermode programs to load the driver and communicate with it.

## Install & Usage 

Use Visual Studio to compile driver in `driver.c`, compile `load_driver.c` and `usermode.c`. Load the driver with `load_driver.exe` (descriptive name) and use `usermode.c` to communicate. Dbgview can be used to see the driver's log.

## Demo

![Screenshot usermode](res/usermode.png)

![Screenshot driver](res/driver.png)