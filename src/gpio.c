#include <stdint.h>

// Mettre un pin à 1
#define SET_PIN_HIGH(PORT, BIT)   ((PORT) |=  (1 << (BIT)))

// Mettre un pin à 0
#define SET_PIN_LOW(PORT, BIT)    ((PORT) &= ~(1 << (BIT)))

// Lire l'état d'un pin
#define GET_PIN_STAT(PIN_REG, BIT)  (((PIN_REG) & (1 << (BIT))) ? 1 : 0)

// Configurer pin en sortie
#define SET_PIN_OUTPUT(DDR, BIT)   ((DDR) |=  (1 << (BIT)))

// Configurer pin en entrée
#define SET_PIN_INPUT(DDR, BIT)    ((DDR) &= ~(1 << (BIT)))

// Activer pull-up
#define ENABLE_PULLUP(PORT, BIT)   ((PORT) |= (1 << (BIT)))

// Structure GPIO
typedef struct
{
    volatile uint8_t* PORT;
    volatile uint8_t* PIN;
    volatile uint8_t* DDR;
    uint8_t bit;
} GPIO_t;
