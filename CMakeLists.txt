cmake_minimum_required(VERSION 3.20)
project(FAIT_LINUX C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(FAIT-LINUX.elf
    src/boot.S
    src/kernel.c
)

target_compile_options(FAIT-LINUX.elf PRIVATE
    $<$<COMPILE_LANGUAGE:C>:-ffreestanding;-fno-stack-protector;-fno-pic;-mno-red-zone;-mcmodel=kernel;-Wall;-Wextra;-Werror>
    $<$<COMPILE_LANGUAGE:ASM>:-ffreestanding;-fno-pic;-mno-red-zone;-mcmodel=kernel>
)

target_link_options(FAIT-LINUX.elf PRIVATE
    -nostdlib
    -static
    -no-pie
    -Wl,-T,${CMAKE_SOURCE_DIR}/linker.ld
    -Wl,--build-id=none
)

set_target_properties(FAIT-LINUX.elf PROPERTIES
    OUTPUT_NAME "FAIT-LINUX"
    SUFFIX ".elf"
    LINKER_LANGUAGE C
)
