#include <avr/io.h>
#include <stdint.h>
#include <stdbool.h>
#include "bitbangUartCfg.h"

#define Baudrate 9600       // UART baud rate
#define F_CPU 16000000UL    // CPU frequency = 16 MHz


// UART Configuration


// Define a software UART instance on specific pins
BitBangUart_t myuart = {
    .baud = Baudrate,

    .tx = {                  // Transmit pin configuration
        .PORT = &PORTB,      // PORT register for output
        .PIN  = &PINB,       // PIN register for input
        .DDR  = &DDRB,       // Data Direction Register
        .bit  = 5            // Use PB5 as TX
    },

    .rx = {                  // Receive pin configuration
        .PORT = &PORTB,      // PORT register (for pull-up)
        .PIN  = &PINB,       // PIN register for reading
        .DDR  = &DDRB,       // Data Direction Register
        .bit  = 4            // Use PB4 as RX
    }
};


// MAIN


int main(void)
{
    // Initialize the software UART
    BitBangUart_Init(&myuart);

    // Simple startup test: send a message
    Send_text(&myuart, "Software UART Ready\r\n");

    while (1)
    {
        // Echo test: check if a byte is available on RX
        if(BitBangUart_Available(&myuart))
        {
            uint8_t c = BitBangUart_ReadByte(&myuart);   // read the byte

            BitBangUart_SendByte(&myuart, c);           // send it back (echo)
        }
    }

    return 0;
}
