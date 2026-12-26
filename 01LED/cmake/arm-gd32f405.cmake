set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR cortex-m4)

set(ARM_TOOLCHAIN_DIR
        "C:/ST/STM32CubeCLT_1.23.0/GNU-tools-for-STM32/bin")

set(CMAKE_C_COMPILER
        "${ARM_TOOLCHAIN_DIR}/arm-none-eabi-gcc.exe")

set(CMAKE_ASM_COMPILER
        "${ARM_TOOLCHAIN_DIR}/arm-none-eabi-gcc.exe")

set(CMAKE_OBJCOPY
        "${ARM_TOOLCHAIN_DIR}/arm-none-eabi-objcopy.exe"
        CACHE FILEPATH "ARM objcopy")

set(CMAKE_SIZE
        "${ARM_TOOLCHAIN_DIR}/arm-none-eabi-size.exe"
        CACHE FILEPATH "ARM size")

# 关键：编译器检查时只编译静态库，不尝试链接 Windows 可执行文件
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
