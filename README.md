# Scuffed-C-Library
A partial, proof-of-concept implementation of standard C functions.

This library aims to reimplement parts of the standard C library without using the standard library itself. Currently, only Windows and Linux are supported.

> **NOTE:** Only small portions of a few functions, like printf and scanf, have been implemented!\
> For instance, only the %d, %f, and %s specifiers for printf are available.

# Usage

Currently, implemented functions begin with `custom_` and are suffixed by their normal function name.

For example, to call printf, include `stdio.h` with `#include "stdio.h"` and call `custom_printf()`.

# Building

CMake is used to build the library and sample programs. No external libraries outside of most compilers are needed.

The following commands can be used to compile the library (libScuffedCLibrary.a) and sample programs (SampleMain, SampleCalculator).

```sh
mkdir build
cmake -B build
cmake --build build
```
