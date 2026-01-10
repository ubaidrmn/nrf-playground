#include <zephyr.h>
#include <device.h>
#include <drivers/gpio.h>

#define LED0_NODE DT_ALIAS(led0)
#define LED1_NODE DT_ALIAS(led1)
#define LED2_NODE DT_ALIAS(led2)
#define LED3_NODE DT_ALIAS(led3)

struct led {
    const struct device *dev;
    gpio_pin_t pin;
    gpio_flags_t flags;
};

void main(void)
{
    struct led leds[] = {
        { .dev = device_get_binding(DT_GPIO_LABEL(LED0_NODE, gpios)),
          .pin = DT_GPIO_PIN(LED0_NODE, gpios),
          .flags = DT_GPIO_FLAGS(LED0_NODE, gpios) },
        { .dev = device_get_binding(DT_GPIO_LABEL(LED1_NODE, gpios)),
          .pin = DT_GPIO_PIN(LED1_NODE, gpios),
          .flags = DT_GPIO_FLAGS(LED1_NODE, gpios) },
        { .dev = device_get_binding(DT_GPIO_LABEL(LED2_NODE, gpios)),
          .pin = DT_GPIO_PIN(LED2_NODE, gpios),
          .flags = DT_GPIO_FLAGS(LED2_NODE, gpios) },
        { .dev = device_get_binding(DT_GPIO_LABEL(LED3_NODE, gpios)),
          .pin = DT_GPIO_PIN(LED3_NODE, gpios),
          .flags = DT_GPIO_FLAGS(LED3_NODE, gpios) }
    };

    for (int i = 0; i < 4; i++) {
        if (leds[i].dev == NULL) return;
        gpio_pin_configure(leds[i].dev, leds[i].pin, GPIO_OUTPUT_ACTIVE | leds[i].flags);
    }

    while (1) {
        for (int i = 0; i < 4; i++) {
            gpio_pin_set(leds[i].dev, leds[i].pin, 1);
            k_msleep(300);
            gpio_pin_set(leds[i].dev, leds[i].pin, 0);
        }
    }
}
