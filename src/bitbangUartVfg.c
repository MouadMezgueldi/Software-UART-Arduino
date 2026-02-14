#include <stdint.h>
#include <stdbool.h>
#include "gpio.h"
#include <stdlib.h>
#include "../include/bitbangUartCfg.h"

// Check if a byte is available to read on RX pin
bool BitBangUart_Available(BitBangUart_t* uart)
{
    // RX is active LOW when data is available
    return !GET_PIN_STAT(*(uart->rx.PIN), uart->rx.bit);
}

// Initialize the software UART
void BitBangUart_Init(BitBangUart_t* uart)
{
    // Configure TX as output
    SET_PIN_OUTPUT(*(uart->tx.DDR), uart->tx.bit);
    
    // Configure RX as input
    SET_PIN_INPUT(*(uart->rx.DDR), uart->rx.bit);
    
    // Enable pull-up resistor on RX
    ENABLE_PULLUP(*(uart->rx.PORT), uart->rx.bit);
    
    // Set TX idle state HIGH
    SET_PIN_HIGH(*(uart->tx.PORT), uart->tx.bit);
    
    // Calculate bit delay cycles based on CPU frequency and baud rate
    #ifndef F_CPU
    #define F_CPU 16000000UL // Default CPU frequency = 16 MHz
    #endif
    uart->bit_delay_cycles = F_CPU / uart->baud;
}

// Delay for one full bit duration
static void uart_delay(BitBangUart_t* uart)
{
    volatile uint32_t count = uart->bit_delay_cycles / 4;
    while(count--)
        __asm__("nop"); // do nothing
}

// Delay for half a bit duration (used for centering on start bit)
static void uart_delay_half(BitBangUart_t* uart)
{
    volatile uint32_t count = uart->bit_delay_cycles / 8;
    while(count--)
        __asm__("nop");
}

// Send a single byte over UART (LSB first)
void BitBangUart_SendByte(BitBangUart_t* uart, uint8_t data)
{
    // START BIT = LOW
    SET_PIN_LOW(*(uart->tx.PORT), uart->tx.bit);
    uart_delay(uart);

    // DATA BITS (Least Significant Bit first)
    for(int i = 0; i < 8; i++)
    {
        if(data & (1 << i))
            SET_PIN_HIGH(*(uart->tx.PORT), uart->tx.bit);
        else
            SET_PIN_LOW(*(uart->tx.PORT), uart->tx.bit);

        uart_delay(uart);
    }

    // STOP BIT = HIGH
    SET_PIN_HIGH(*(uart->tx.PORT), uart->tx.bit);
    uart_delay(uart);
}

// Send a null-terminated string over UART
void Send_text(BitBangUart_t* uart, char* text)
{
    if (!text) return;

    while(*text)
    {
        BitBangUart_SendByte(uart, *text);
        text++;
    }
}

// Read a single byte from UART
uint8_t BitBangUart_ReadByte(BitBangUart_t* uart)
{
    uint8_t data = 0;

    // Wait for START BIT (LOW)
    while(GET_PIN_STAT(*(uart->rx.PIN), uart->rx.bit)); // wait until pin goes LOW

    uart_delay_half(uart); // move to the middle of the start bit
    uart_delay(uart);      // move to the center of first data bit

    // Read 8 data bits (LSB first)
    for(int i = 0; i < 8; i++)
    {
        uart_delay(uart); // wait full bit duration
        if(GET_PIN_STAT(*(uart->rx.PIN), uart->rx.bit))
            data |= (1 << i);
    }

    // Wait for STOP BIT
    uart_delay(uart);

    return data;
}

// Read multiple bytes into a buffer
void readText(BitBangUart_t *uart, char* buffer, int size)
{
    if(size <= 0 || buffer == NULL) return;

    for(int i = 0; i < size; i++)
    {
        buffer[i] = BitBangUart_ReadByte(uart);
    }
}
