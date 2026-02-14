# Software UART (Bit-Banging) for Arduino Uno

## Overview

This project implements a **Software UART** (Universal Asynchronous Receiver/Transmitter) using **bit-banging** on an AVR microcontroller. It allows serial communication on **any digital pins** without using the hardware UART.

The library supports:

* Sending and receiving bytes
* Sending null-terminated strings
* Configurable baud rate
* Flexible TX/RX pin assignment

> ⚠️ **Note:** This project is built for **Arduino Uno (ATmega328P)** and **has not been tested yet**. Use carefully and validate timing before deploying in critical applications.

---

## Features

* Full software UART implementation (TX and RX)
* Configurable baud rate (default 9600 bps)
* Works with any GPIO pins
* Blocking read/write functions
* Supports string transmission
* Echo test example included

---

## File Structure

```
.
├── include/
│   ├── gpio.h             # GPIO macros and structure
│   └── bitbangUartCfg.h   # Software UART configuration and function prototypes
├── src/
│   ├── bitbangUart.c      # Implementation of software UART
│   └── main.c             # Example main program with echo test
└── README.md              # This documentation
```

---

## GPIO Library (`gpio.h`)

Provides basic GPIO operations for AVR:

* `SET_PIN_HIGH(PORT, BIT)` – Set a pin HIGH
* `SET_PIN_LOW(PORT, BIT)` – Set a pin LOW
* `GET_PIN_STAT(PIN_REG, BIT)` – Read a pin’s state
* `SET_PIN_OUTPUT(DDR, BIT)` – Configure a pin as output
* `SET_PIN_INPUT(DDR, BIT)` – Configure a pin as input
* `ENABLE_PULLUP(PORT, BIT)` – Enable internal pull-up resistor

`GPIO_t` structure holds:

* `PORT`, `PIN`, `DDR` pointers
* Pin bit number

---

## Software UART (`bitbangUartCfg.h` & `bitbangUart.c`)

### Structure

```c
typedef struct
{
    uint32_t baud;            // Baud rate
    GPIO_t tx;                // Transmit pin
    GPIO_t rx;                // Receive pin
    uint32_t bit_delay_cycles; // CPU cycles per bit
} BitBangUart_t;
```

### Functions

* `void BitBangUart_Init(BitBangUart_t* uart)` – Initialize UART, configure pins, pull-up, calculate delay
* `bool BitBangUart_Available(BitBangUart_t* uart)` – Check if RX pin has a start bit
* `void BitBangUart_SendByte(BitBangUart_t* uart, uint8_t data)` – Send a single byte (LSB first)
* `uint8_t BitBangUart_ReadByte(BitBangUart_t* uart)` – Read a single byte from RX (blocking)
* `void Send_text(BitBangUart_t* uart, char* text)` – Send a null-terminated string
* `void readText(BitBangUart_t *uart, char* buffer, int size)` – Read multiple bytes into a buffer

---

## Example Main Program (`main.c`)

Demonstrates a simple **echo application**:

```c
int main(void)
{
    // Initialize software UART
    BitBangUart_Init(&myuart);

    // Send startup message
    Send_text(&myuart, "Software UART Ready\r\n");

    while (1)
    {
        // Echo received bytes
        if(BitBangUart_Available(&myuart))
        {
            uint8_t c = BitBangUart_ReadByte(&myuart);
            BitBangUart_SendByte(&myuart, c);
        }
    }
    return 0;
}
```

---

## Pin Configuration

Example for Arduino Uno (`PORTB`):

| Function | Pin | AVR Pin |
| -------- | --- | ------- |
| TX       | PB5 | Output  |
| RX       | PB4 | Input   |

You can modify `BitBangUart_t` to use **other digital pins**.

---

## Baud Rate

* Set the `baud` member of `BitBangUart_t` to the desired speed.
* `F_CPU` (CPU frequency) must be defined (default 16 MHz).
* The library calculates delays automatically.

---

## How It Works

1. **TX Pin**:

   * Start bit = LOW
   * Data bits = LSB first
   * Stop bit = HIGH

2. **RX Pin**:

   * Waits for start bit
   * Samples each bit in the middle
   * Stop bit ensures proper timing

3. **Timing**:

   * `uart_delay` ensures correct bit duration
   * `uart_delay_half` is used to sample start bit in the middle

---

## Notes

* Blocking UART – CPU cannot do other tasks while sending/receiving.
* Timing critical for higher baud rates.
* **Arduino Uno specific**, not tested yet.

---

## Example Usage

```c
BitBangUart_t uart = {
    .baud = 9600,
    .tx = { &PORTB, &PINB, &DDRB, 5 },
    .rx = { &PORTB, &PINB, &DDRB, 4 }
};

BitBangUart_Init(&uart);
Send_text(&uart, "Hello World!\r\n");

if(BitBangUart_Available(&uart))
{
    uint8_t received = BitBangUart_ReadByte(&uart);
    BitBangUart_SendByte(&uart, received); // Echo back
}
```

---

## License

Open-source – free to use, modify, and distribute for educational or personal purposes.

