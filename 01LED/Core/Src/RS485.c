#include "Core/Inc/RS485.h"

#include "gd32f4xx_gpio.h"

void RS485_Init() {
    //配置GPIO工作模式与参数
    /*
    *1.打开对应端口的时钟
    *2.配置IO输入输出模式
    *3.配置IO输入输出参数
    *4.配置IO初始化状态
    */
    //485使能引脚，接收使能RE#,发送使能DE，短接作为485_EN使用，高电平：发送使能，低电平：接收使能
    rcu_periph_clock_enable(RCU_GPIOC);

    gpio_bit_reset(GPIOC,GPIO_PIN_13);

    gpio_mode_set(GPIOC,
                  GPIO_MODE_OUTPUT,
                  GPIO_PUPD_NONE,
                  GPIO_PIN_13);

    gpio_output_options_set(GPIOC,
                             GPIO_OTYPE_PP,
                             GPIO_OSPEED_50MHZ,
                             GPIO_PIN_13);

    gpio_bit_reset(GPIOC,GPIO_PIN_13);
    //配置串口工作模式与参数
    /*
     *
     */



}
