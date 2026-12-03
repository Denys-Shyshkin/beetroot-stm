#include "app.h"
#include "main.h"
#include <stdbool.h>

#define BUTTON_DEBOUNCE_MS 20

extern volatile uint32_t ticks_ms;

static uint32_t blink_intervals_ms[] = {1000, 500, 100};
static uint8_t max_interval_index = sizeof(blink_intervals_ms) / sizeof(blink_intervals_ms[0]);

static bool is_led_on = false;
static uint8_t interval_index = 0;
static uint32_t last_led_state_change_ms;

static bool button_stable_state;
static bool last_button_read;
static uint32_t last_button_changed_ms;

static void led_set(bool is_on) {
    LED_GPIO_Port->BSRR = is_on ? GPIO_BSRR_BS12 : GPIO_BSRR_BR12;
}

static bool button_get_level(void) {
    return (BTN_GPIO_Port->IDR & GPIO_IDR_ID1) != 0;
}

static void led_init(void) {
    led_set(false);
    last_led_state_change_ms = ticks_ms;
}

static void button_init(void) {
    last_button_read = button_get_level();
    button_stable_state = last_button_read;
    last_button_changed_ms = ticks_ms;
}

void app_init(void) {
    led_init();
    button_init();
}

void app_loop(void) {
    uint32_t now = ticks_ms;

    bool button_read = button_get_level();

    if (button_read != last_button_read) {
        last_button_changed_ms = now;
    }

    if (now - last_button_changed_ms >= BUTTON_DEBOUNCE_MS) {
        if (button_read != button_stable_state) {
            button_stable_state = button_read;

            if (button_read == 0) {
            	interval_index++;

				if (interval_index >= max_interval_index) {
					interval_index = 0;
				}
            }
        }
    }

    last_button_read = button_read;

    if (now - last_led_state_change_ms >= blink_intervals_ms[interval_index]) {
		is_led_on = !is_led_on;
		led_set(is_led_on);

		last_led_state_change_ms = now;
	}

}
