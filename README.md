# Overview
hexconv is a command-line utility that converts decimal values to hexadecimal, and hexadecimal to decimal.

It automatically detects if the value provided is decimal or hexadecimal. It then performs the conversion and outputs the result.

The value can be provided by argument, or by standard input. Piping values from the output of other binaries can be done.
# Dependencies
Building the hexconv binary requires no more dependencies than the C standard library. The build process will not work for operating systems other than *NIX based ones.
# Installation
Installation requires two steps:
### 1. Installing Build Dependencies
Install the dependencies listed in the previous section.
### 2. Installing hexconv
In order to build the binary, run the following:
```
git clone https://github.com/sewmo/hexconv.git
cd hexconv
make
./hexconv
```
In order to install it to the system binary directories, run the following:
```
make install
```
In order to uninstall it from the system binary directories, run the following:
```
make uninstall
```
# Technical Overview
Not much to say here. The process of converting a hexadecimal value to decimal, and vice-versa, is relatively simple.
# Notes
The project is finished.
