#include "gd32f4xx.h"
#include "systick.h"
#include "main.h"

#define LED_GPIO_RCU       RCU_GPIOC
#define LED_GPIO_PORT      GPIOC
#define LED_GPIO_PINS      (GPIO_PIN_14 | GPIO_PIN_15)
#define LED_TOGGLE_MS      500U

/*!
    \brief    LED 1ms 任务，由 SysTick_Handler 调用
*/
int i = 0;

void led_spark(void)
{
    static uint32_t tick_ms = 0U;

    tick_ms++;

    if(tick_ms >= LED_TOGGLE_MS) {
        tick_ms = 0U;
        gpio_bit_toggle(LED_GPIO_PORT, LED_GPIO_PINS);
        gpio_bit_toggle(GPIOC, GPIO_PIN_10|GPIO_PIN_11|GPIO_PIN_12);
        i++;
    }
}

int main(void)
{
    /* 使能 GPIOC 时钟 */
    rcu_periph_clock_enable(LED_GPIO_RCU);

    /* 配置 PC14、PC15 为普通输出、无上下拉 */
    gpio_mode_set(LED_GPIO_PORT,
                  GPIO_MODE_OUTPUT,
                  GPIO_PUPD_NONE,
                  LED_GPIO_PINS);
    gpio_mode_set(GPIOC, GPIO_MODE_OUTPUT,GPIO_PUPD_NONE,GPIO_PIN_10|GPIO_PIN_11|GPIO_PIN_12);

    /* 配置 PC14、PC15 为推挽输出、速度 50MHz */
    gpio_output_options_set(LED_GPIO_PORT,
                            GPIO_OTYPE_PP,
                            GPIO_OSPEED_50MHZ,
                            LED_GPIO_PINS);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP,GPIO_OSPEED_50MHZ,GPIO_PIN_10|GPIO_PIN_11|GPIO_PIN_12);
    /* 初始输出高电平；如果 LED 是低电平点亮，也不影响闪烁 */
    gpio_bit_set(LED_GPIO_PORT, LED_GPIO_PINS);
    gpio_bit_reset(GPIOC, GPIO_PIN_10|GPIO_PIN_11|GPIO_PIN_12);

    /* 配置 1ms SysTick，gd32f4xx_it.c 中的 SysTick_Handler 会调用 led_spark() */
    systick_config();

    while(1) {

    }
}
