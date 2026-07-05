#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "commands/commands.h"


int main()
{

    stdio_init_all();
    

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    char buffer[64];
    int index = 0;

    while (true)
    {
        int c = getchar_timeout_us(0);

        if (c == PICO_ERROR_TIMEOUT)
            continue;

        if (c == '\r' || c == '\n')
        {
            buffer[index] = '\0';
            
            execute_command(buffer);
            printf("\r\n>");
            index = 0;
        }
        else if (c == 127 || c == 8)
        {
            if (index > 0)
            {
                index--;
                putchar('\b');
                putchar(' ');
                putchar('\b');
            }
        }
        else if (index < sizeof(buffer) - 1)
        {
            buffer[index++] = c;

            putchar(c);      // echo
        }
    }
}

