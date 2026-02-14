#pragma once 
#include <stdint.h>

// Set a pin to HIGH (1)
#define SET_PIN_HIGH(PORT, BIT)   ((PORT) |=  (1 << (BIT)))

// Set a pin to LOW (0)
#define SET_PIN_LOW(PORT, BIT)    ((PORT) &= ~(1 << (BIT)))

// Read the state of a pin (returns 1 if HIGH, 0 if LOW)
#define GET_PIN_STAT(PIN_REG, BIT)  (((PIN_REG) & (1 << (BIT))) ? 1 : 0)

// Configure a pin as output
#define SET_PIN_OUTPUT(DDR, BIT)   ((DDR) |=  (1 << (BIT)))

// Configure a pin as input
#define SET_PIN_INPUT(DDR, BIT)    ((DDR) &= ~(1 << (BIT)))

// Enable the internal pull-up resistor for a pin
#define ENABLE_PULLUP(PORT, BIT)   ((PORT) |= (1 << (BIT)))

// GPIO structure representing a single pin
typedef struct
{
    volatile uint8_t* PORT; // Pointer to PORT register (controls output)
    volatile uint8_t* PIN;  // Pointer to PIN register (reads input)
    volatile uint8_t* DDR;  // Pointer to DDR register (data direction: input/output)
    uint8_t bit;            // Bit number of the pin in the registers
} GPIO_t;
