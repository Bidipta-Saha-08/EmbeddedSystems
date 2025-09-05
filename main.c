#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "tm4c123gh6pm.h"

#define RED_LED (1 << 1)
#define BLUE_LED (1 << 2)
#define GREEN_LED (1 << 3)
#define SW1 (1 << 4)
#define SW2 (1 << 0)

int main(void)
{
    SYSCTL_RCGC2_R |=   0x00000020;      // ENABLE CLOCK TO GPIOF
    GPIO_PORTF_LOCK_R = 0x4C4F434B;      // UNLOCK COMMIT REGISTER
    GPIO_PORTF_CR_R   = 0x1F;            // MAKE PORTF0 CONFIGURABLE
    GPIO_PORTF_DEN_R  = 0x1E;            // SET PORTF PINS 4 PIN
    GPIO_PORTF_DIR_R  = 0x0E;            // SET PORTF4 PIN AS INPUT USER SWITCH PIN
    GPIO_PORTF_PUR_R  = 0x10;            // PORTF4 IS PULLED UP

    GPIO_PORTF_DATA_R = 0x0;             // LED OFF
    int arr[] = {0x0, RED_LED, RED_LED | BLUE_LED, BLUE_LED, GREEN_LED | BLUE_LED, GREEN_LED | BLUE_LED | RED_LED, GREEN_LED | RED_LED, GREEN_LED};
    int i = 0;
    int prev = GPIO_PORTF_DATA_R & SW1;
    int current = GPIO_PORTF_DATA_R & SW1;
    while(1)
    {
        current = GPIO_PORTF_DATA_R & SW1;

        if (prev && !current){
            i++;
            i = i % 8;
            prev = 0;
            GPIO_PORTF_DATA_R = arr[i];
        }
        if (!prev && current){
            prev = 16;
        }
    }
}
