#include "config.h"

int main(void)
{
    DDRB |= (1 << PB5);
    while (1)
    {
        Button_Blink();
    }
}