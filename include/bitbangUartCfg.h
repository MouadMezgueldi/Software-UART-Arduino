#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "gpio.h"
#include <stdlib.h>

// Structure representing a software UART (bit-banging)
typedef struct
{
    uint32_t baud;            // Baud rate (bits per second)
    GPIO_t tx;                // Transmit pin
    GPIO_t rx;                // Receive pin
    uint32_t bit_delay_cycles; // Delay in CPU cycles for one bit timing
} BitBangUart_t;

// Check if a byte is available to read from the UART
bool BitBangUart_Available(BitBangUart_t* uart);

// Initialize the software UART (configure pins, calculate delay)
void BitBangUart_Init(BitBangUart_t* uart);

// Internal delay functions for bit timing
static void uart_delay(BitBangUart_t* uart);       // Full bit delay
static void uart_delay_half(BitBangUart_t* uart);  // Half bit delay

// Send a single byte over the UART
void BitBangUart_SendByte(BitBangUart_t* uart, uint8_t data);

// Send a null-terminated string over the UART
void Send_text(BitBangUart_t* uart, char* text);

// Read a single byte from the UART (blocking)
uint8_t BitBangUart_ReadByte(BitBangUart_t* uart);

// Read multiple characters into a buffer (up to 'size')
void readText(BitBangUart_t *uart, char* buffer, int size);
