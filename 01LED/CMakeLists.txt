#1. CMake 最低版本和工程名
#2. 全局编译标准
#3. 链接脚本、启动文件等路径变量
#4. 应用源码和外设库源码列表
#5. 定义最终目标 elf
#6. 头文件搜索路径
#7. 芯片宏定义
#8. 编译、汇编、链接参数
#9. 编译后处理：size、hex、bin
#同一芯片系列可复用文件内容。根据工程文件、源文件、头文件进行客观修改、适配与移植


#声明最低cmake版本
cmake_minimum_required(VERSION 3.22)

#配置工程名，使用C与ASM语言编译
project(GD32F405_01LED C ASM)

# C 语言标准，必须编译器支持
#通过${}取值
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# 可执行文件名称
set(TARGET_ELF ${PROJECT_NAME}.elf)

# 链接脚本和启动文件
set(LINKER_SCRIPT
        "${CMAKE_CURRENT_SOURCE_DIR}/gd32f405_407_xG_flash.ld")

set(STARTUP_FILE
        "${CMAKE_CURRENT_SOURCE_DIR}/startup_gd32f405_425.S")

# 应用层源文件列表
set(APP_SOURCES
        "Core/Src/main.c"
        "Core/Src/gd32f4xx_it.c"
        "Core/Src/systick.c"
        "Core/Src/system_gd32f4xx.c"
        "Core/Src/RS485.c"
        Core/Inc/RS485.h
)

# 点灯阶段只加入需要的标准外设驱动，避免把 ENET、EXMC、TLI 等不适用的外设也编译进来
#需要哪个外设就加入对应源文件
set(PERIPHERAL_SOURCES
        "Drivers/GD32F4xx_Driver/Src/gd32f4xx_gpio.c"
        "Drivers/GD32F4xx_Driver/Src/gd32f4xx_rcu.c"
        "Drivers/GD32F4xx_Driver/Src/gd32f4xx_misc.c"
        "Drivers/GD32F4xx_Driver/Src/gd32f4xx_usart.c"
)

#启动文件汇编程序、应用程序、外设库代码编译并链接成一个可执行目标.elf
add_executable(${TARGET_ELF}
        ${STARTUP_FILE}
        ${APP_SOURCES}
        ${PERIPHERAL_SOURCES}
)

# 头文件包含路径，不同于QT的头文件列表
target_include_directories(${TARGET_ELF} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}"
        "Core/Inc"
        "Drivers/CMSIS/Include"
        "Drivers/CMSIS/Device/GD/GD32F4xx/Include"
        "Drivers/GD32F4xx_Driver/Inc"
)

# 芯片和库相关宏
target_compile_definitions(${TARGET_ELF} PRIVATE
        GD32F405
        USE_STDPERIPH_DRIVER

        # 如果你的板子使用 8MHz 外部晶振，再打开下面这一行：
        # HXTAL_VALUE=8000000U
)

# Cortex-M4F 编译参数
set(MCU_FLAGS
        -mcpu=cortex-m4
        -mthumb
        -mfpu=fpv4-sp-d16
        -mfloat-abi=hard
)

#编译选项
target_compile_options(${TARGET_ELF} PRIVATE
        ${MCU_FLAGS}

        -ffunction-sections
        -fdata-sections
        -Wall
        -Wextra
        -g3
        -O0

        $<$<COMPILE_LANGUAGE:C>:-std=c99>
)

#链接选项
target_link_options(${TARGET_ELF} PRIVATE
        ${MCU_FLAGS}

        "-T${LINKER_SCRIPT}"
        "-Wl,-Map=${PROJECT_NAME}.map,--cref"
        -Wl,--gc-sections

        --specs=nano.specs
)

# 从当前 ARM GCC 所在目录查找 objcopy 和 size
get_filename_component(ARM_BIN_DIR "${CMAKE_C_COMPILER}" DIRECTORY)

find_program(ARM_OBJCOPY
        NAMES arm-none-eabi-objcopy
        PATHS "${ARM_BIN_DIR}"
)

find_program(ARM_SIZE
        NAMES arm-none-eabi-size
        PATHS "${ARM_BIN_DIR}"
)

if(NOT ARM_OBJCOPY OR NOT ARM_SIZE)
    message(FATAL_ERROR "未找到 arm-none-eabi-objcopy 或 arm-none-eabi-size，请检查 ARM 工具链路径")
endif()

# 编译后生成 HEX、BIN，并显示 Flash/RAM 占用
add_custom_command(TARGET ${TARGET_ELF} POST_BUILD
        COMMAND "${ARM_SIZE}"
        "$<TARGET_FILE:${TARGET_ELF}>"

        COMMAND "${ARM_OBJCOPY}"
        -O ihex
        "$<TARGET_FILE:${TARGET_ELF}>"
        "${PROJECT_NAME}.hex"

        COMMAND "${ARM_OBJCOPY}"
        -O binary
        "$<TARGET_FILE:${TARGET_ELF}>"
        "${PROJECT_NAME}.bin"

        VERBATIM
)
