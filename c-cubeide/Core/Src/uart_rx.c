#include "uart_rx.h"
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "main.h"

extern UART_HandleTypeDef huart1;

#define RX_BUFFER_SIZE 64U

static volatile uint32_t head, tail;
static volatile uint8_t rx_buffer[RX_BUFFER_SIZE];
static volatile uint32_t rx_dropped, error_count;
static char line[UART_RX_LINE_SIZE];
static bool overflow_flag;
static uint8_t rx_byte;
static size_t line_len;

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart->Instance == USART1) {
		uint32_t next = (head + 1U) % RX_BUFFER_SIZE;
		if (tail != next) {
			rx_buffer[head] = rx_byte;
			head = next;
		}
		else {
			rx_dropped ++;
		}
		HAL_UART_Receive_IT(huart, &rx_byte, 1);
	}
}

void uart_rx_start(void)
{
	tail = 0U;
	head = 0U;
	line_len = 0U;
	rx_dropped = 0U;
	error_count = 0U;
	overflow_flag = false;
	HAL_UART_Receive_IT(&huart1, &rx_byte, 1);
}

static bool uart_get(uint8_t *byte)
{
	if (tail == head) return false;
	*byte = rx_buffer[tail];
	tail = (tail + 1U) % RX_BUFFER_SIZE;
	return true;
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
	if (huart->Instance == USART1) {
		error_count += 1;
		HAL_UART_Receive_IT(huart, &rx_byte, 1);
	}
}

bool uart_rx_poll(char *out, size_t out_size)
{
	// Prevent wrong caller pass
	if (out == NULL || out_size == 0) return false;

	uint8_t b;
	while (uart_get(&b)) {
		if (b == '\n' || b == '\r' ) { // Handle terminators
			if (!overflow_flag && line_len < out_size && line_len > 0) {
				// Copy payload bytes, then terminate
				memcpy(out, line, line_len);
				out[line_len] = '\0';

				// Reset state
				line_len = 0;
				overflow_flag = false;

				return true;
			}

			// Reset state
			line_len = 0U;
			overflow_flag = false;
		}
		else if (!overflow_flag) { // Handle normal chars
			if (line_len < UART_RX_LINE_SIZE - 1U) {
				// Store byte
				line[line_len] = (char)b;
				line_len ++;
			}
			else {
				overflow_flag = true;
			}
		}
	}
	return false;
}

uint32_t uart_rx_dropped(void)
{
	return rx_dropped;
}

uint32_t uart_rx_errors(void)
{
	return error_count;
}
