# Scuffed-C-Library
A partial, proof-of-concept implementation of standard C functions.

This library aims to reimplement parts of the standard C library without using the standard library itself. Currently, only Windows and Linux are supported.

> **NOTE:** Only small portions of a few functions, like printf and scanf, have been implemented!\
> For instance, only the %d, %f, and %s specifiers for printf are available.

![Calculator Demo](screenshots/calculator_demo.jpg)

# Usage

Releases of the library and sample programs can be found at https://fractured-sky.itch.io/scuffed-c-library.

To run the sample programs in the `demo` folder, simply run them in the **terminal/console**.

To use the library, include it when compiling a program. For example, the calculator demo could be compiled using `gcc src/calculator.c lib/libScuffedCLibrary.a -Iinclude/ -o calculator` if the library was in the `lib` folder and its headers were in the `include` folder.

Currently, implemented functions begin with `custom_` and are suffixed by their normal function name.

For example, to call printf, include `stdio.h` with `#include "stdio.h"` and call `custom_printf()`.

# Building

CMake, version 3.23 or higher, is used to build the library and sample programs. No external libraries outside of most compilers are needed.

On Windows, the CMake file currently targets the MinGW gcc compiler, such as the one bundled in w64devkit ([repository](https://github.com/skeeto/w64devkit)).

The following commands can be used to compile the library (libScuffedCLibrary.a) and sample programs (SampleMain, SampleCalculator).

```sh
mkdir build
cmake -B build
cmake --build build
```

To install the library into the current directory, the following command can be used.

```sh
mkdir install
cmake --install build --prefix=install
```

Afterwards, there should be a new `install` folder with:

- The main library in the `lib` folder
- The library's headers in the `include` folder
- Sample programs in the `demo` folder

Some options can be enabled with CMake to configure the build:

- `OVERRIDE_COMPILER_START`: Replace the compiler's default entrypoint code with a custom `_start` implementation. **NOTE:** Currently, this option only works on Linux.
- `ENABLE_STDLIB`: Compiles with standard libraries enabled. When `DEBUG` is enabled, this option also *enables address sanitizer* on Linux. **NOTE:** This option is currently enabled on Windows by default to provide default entrypoints.
- `DEBUG`: Compiles with debug flags, like `-g`, enabled. When `ENABLE_STDLIB` is also enabled, this option *enables address sanitizer* on Linux.
