#include "commands.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "pico/stdlib.h"


command_t commands[] = {
    {"help", "Affiche la liste des commandes", cmd_help},
    {"led",  "Controle la LED (on/off/toggle)", cmd_led},
    {"gpio", "Controle une GPIO (gpio <pin> <on/off>)", cmd_gpio},
};


int parse_args(char *line, char **argv)
{
    int argc = 0;

    while (*line)
    {
        // skip spaces
        while (*line == ' ') line++;

        if (*line == '\0') break;

        argv[argc++] = line;

        while (*line && *line != ' ')
            line++;

        if (*line)
        {
            *line = '\0';
            line++;
        }

        if (argc >= MAX_ARGS)
            break;
    }

    return argc;
}


void execute_command(char *line)
{
    char *argv[MAX_ARGS];
    int argc = parse_args(line, argv);

    if (argc == 0)
        return;

    for (int i = 0; i < NB_COMMANDS; i++)
    {
        if (strcmp(argv[0], commands[i].name) == 0)
        {
            commands[i].function(argc, argv, i);
            return;
        }
    }

    printf("\r\nUnknown command: %s\r\n", argv[0]);
}


void cmd_help(int argc, char **argv, uint8_t cmd_index)
{
    printf("Commandes disponibles:\r\n");

    for (int i = 0; i < NB_COMMANDS; i++)
    {
        printf("  %-8s - %s\r\n",
            commands[i].name,
            commands[i].description);
    }
}




void cmd_led(int argc, char **argv, uint8_t cmd_index)
{
    if (argc < 2)
    {
        printf("Usage : %s\r\n",commands[cmd_index].description);
        return;
    }

    if (strcmp(argv[1], "on") == 0)
        gpio_put(LED_PIN, 1);

    else if (strcmp(argv[1], "off") == 0)
        gpio_put(LED_PIN, 0);

    else if (strcmp(argv[1], "toggle") == 0)
        gpio_xor_mask(1u << LED_PIN);

    else
        printf("Argument invalide\r\n");
}


void cmd_gpio(int argc, char **argv, uint8_t cmd_index)
{
    if (argc < 3)
    {
        printf("Usage : %s\r\n",commands[cmd_index].description);
        return;
    }

    int pin = atoi(argv[1]);

    gpio_init(pin);
    gpio_set_dir(pin, GPIO_OUT);

    if (strcmp(argv[2], "on") == 0)
        gpio_put(pin, 1);
    else if (strcmp(argv[2], "off") == 0)
        gpio_put(pin, 0);
}