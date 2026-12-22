#ifndef INC_UART_RX_H_
#define INC_UART_RX_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define UART_RX_LINE_SIZE 32U

void uart_rx_start(void);
bool uart_rx_poll(char *out, size_t out_size);
uint32_t uart_rx_dropped(void);
uint32_t uart_rx_errors(void);

#endif
