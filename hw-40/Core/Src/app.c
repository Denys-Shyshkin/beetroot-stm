#include "app.h"
#include "main.h"
#include <stdbool.h>

#define BUTTON_DEBOUNCE_MS 20

#define UART_HANDLE huart1
#define UART_TX_TIMEOUT_MS 10
#define UART_RX_TIMEOUT_MS 0

extern UART_HandleTypeDef UART_HANDLE;

static bool is_turn_uart_led_on = false;
static bool button_stable_state;
static bool last_button_read;
static uint32_t last_button_changed_ms;

static void led_set(bool is_on) {
    HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, is_on ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

static bool button_get_level(void) {
    return HAL_GPIO_ReadPin(BTN_GPIO_Port, BTN_Pin) == GPIO_PIN_SET;
}

static void led_init(void) {
    led_set(false);
}

static void button_init(void) {
    last_button_read = button_get_level();
    button_stable_state = last_button_read;
    last_button_changed_ms = HAL_GetTick();
}

void app_init(void) {
    led_init();
    button_init();
}

void app_loop(void) {
    uint32_t now = HAL_GetTick();

    bool button_read = button_get_level();

    if (button_read != last_button_read) {
        last_button_changed_ms = now;
    }

    if (now - last_button_changed_ms >= BUTTON_DEBOUNCE_MS) {
        if (button_read != button_stable_state) {
            button_stable_state = button_read;

            if (button_read == 0) {
            	is_turn_uart_led_on = !is_turn_uart_led_on;

                uint8_t message_out = is_turn_uart_led_on ? 0x01 : 0x00;
                HAL_UART_Transmit(&UART_HANDLE, &message_out, sizeof(message_out), UART_TX_TIMEOUT_MS);
            }
        }
    }

    last_button_read = button_read;

    uint8_t message_in;
    HAL_StatusTypeDef status = HAL_UART_Receive(&UART_HANDLE, &message_in, sizeof(message_in), UART_RX_TIMEOUT_MS);
    if (status == HAL_OK) {
    	led_set(message_in == 0x01);
    }

}
