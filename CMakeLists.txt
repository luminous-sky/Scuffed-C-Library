cmake_minimum_required(VERSION 3.23)
project(ScuffedCLibrary LANGUAGES C)


# Compile overrides
if(UNIX)
    option(
        OVERRIDE_COMPILER_START
        "Use a custom _start() implementation instead of the compiler's _start() files"
        TRUE
    )
else()
    # Fix entrypoint and exit functions
    option(
        OVERRIDE_COMPILER_START
        "Use a custom _start() implementation instead of the compiler's _start() files"
        FALSE
    )
endif()


# Compiler flags
if(UNIX)
    option(
        ENABLE_STDLIB
        "Enables compiling with standard libraries and address sanitizer when DEBUG is set"
        FALSE
    )
else()
    # Fix entrypoint and exit functions
    option(
        ENABLE_STDLIB
        "Enables compiling with standard libraries and address sanitizer when DEBUG is set"
        TRUE
    )
endif()

option(
    DEBUG
    "Enables debug flags"
    FALSE
)


# Main library
add_library(ScuffedCLibrary)
target_sources(ScuffedCLibrary
    PRIVATE
        src/num_to_str.c

    PUBLIC FILE_SET HEADERS
    BASE_DIRS src/
    FILES
        src/stdio.h
)
if(WIN32)
    target_sources(ScuffedCLibrary
        PRIVATE src/stdio_win.c
    )
elseif(UNIX)
    target_sources(ScuffedCLibrary
        PRIVATE src/stdio_linux.c
    )
endif()
target_compile_options(ScuffedCLibrary PRIVATE -Wall)

if(NOT ENABLE_STDLIB)
    target_link_options(ScuffedCLibrary PRIVATE -nostdlib)
endif()

if(OVERRIDE_COMPILER_START)
    target_link_options(ScuffedCLibrary PRIVATE -nostartfiles)
    target_sources(ScuffedCLibrary PRIVATE src/start.c)
endif()

if(DEBUG)
    target_compile_options(ScuffedCLibrary PRIVATE -g)

    if(UNIX AND ENABLE_STDLIB)
        target_compile_options(ScuffedCLibrary PRIVATE -fsanitize=address)
        target_link_options(ScuffedCLibrary PRIVATE -fsanitize=address)
    endif()
endif()



# Examples
add_executable(SampleMain)
target_sources(SampleMain
    PRIVATE
        src/main.c
)
target_compile_options(SampleMain PRIVATE -Wall)
target_link_libraries(SampleMain PUBLIC ScuffedCLibrary)

if(NOT ENABLE_STDLIB)
    target_link_options(SampleMain PRIVATE -nostdlib)
endif()

if(OVERRIDE_COMPILER_START)
    target_link_options(SampleMain PRIVATE -nostartfiles)
endif()

if(DEBUG)
    target_compile_options(SampleMain PRIVATE -g)

    if(UNIX AND ENABLE_STDLIB)
        target_compile_options(SampleMain PRIVATE -fsanitize=address)
        target_link_options(SampleMain PRIVATE -fsanitize=address)
    endif()
endif()


add_executable(SampleCalculator)
target_sources(SampleCalculator
    PRIVATE
        src/calculator.c
)
target_compile_options(SampleCalculator PRIVATE -Wall)
target_link_libraries(SampleCalculator PUBLIC ScuffedCLibrary)

if(NOT ENABLE_STDLIB)
    target_link_options(SampleCalculator PRIVATE -nostdlib)
endif()

if(OVERRIDE_COMPILER_START)
    target_link_options(SampleCalculator PRIVATE -nostartfiles)
endif()

if(DEBUG)
    target_compile_options(SampleCalculator PRIVATE -g)

    if(UNIX AND ENABLE_STDLIB)
        target_compile_options(SampleCalculator PRIVATE -fsanitize=address)
        target_link_options(SampleCalculator PRIVATE -fsanitize=address)
    endif()
endif()


install(TARGETS ScuffedCLibrary FILE_SET HEADERS)
install(TARGETS SampleMain SampleCalculator DESTINATION demo/)
