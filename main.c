#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "tm4c123gh6pm.h"

int main(void)
{
    SYSCTL_RCGC2_R |=   0x00000020;      // ENABLE CLOCK TO GPIOF
    GPIO_PORTF_LOCK_R = 0x4C4F434B;      // UNLOCK COMMIT REGISTER
    GPIO_PORTF_CR_R   = 0x1F;            // MAKE PORTF0 CONFIGURABLE
    GPIO_PORTF_DEN_R  = 0x1E;            // SET PORTF PINS 4 PIN
    GPIO_PORTF_DIR_R  = 0x0E;            // SET PORTF4 PIN AS INPUT USER SWITCH PIN
    GPIO_PORTF_PUR_R  = 0x10;            // PORTF4 IS PULLED UP

    GPIO_PORTF_DATA_R = 0x0;             // LED OFF
    int arr[] = {0xA,  0x8, 0x4, 0x06, 0x5, 0x2, 0xC, 0xE};
    int i = 0;
    int prev = GPIO_PORTF_DATA_R & 0x10;
    int current = GPIO_PORTF_DATA_R & 0x10;
    while(1)
    {
        current = GPIO_PORTF_DATA_R & 0x10;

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
