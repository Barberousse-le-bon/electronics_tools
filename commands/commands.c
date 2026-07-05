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

void trim(char *s)
{
    for (int i = 0; s[i]; i++)
    {
        if (s[i] == '\r' || s[i] == '\n')
        {
            s[i] = '\0';
            break;
        }
    }
}

uint8_t parse_int(const char *str, int *out)
{
    char *end;

    long val = strtol(str, &end, 10);

    if (*end != '\0') {
        return 0; // caractères invalides
    }
    *out = (int)val;
    return 1;
}

void execute_command(char *line)
{
    trim(line);
    char *argv[MAX_ARGS];
    int argc = parse_args(line, argv);

    if (argc == 0 || argc >= MAX_ARGS-1)
        return;

    for (int i = 0; i < NB_COMMANDS; i++)
    {
        if (strcmp(argv[0], commands[i].name) == 0)
        {
            commands[i].function(argc, argv);
            
            return;
        }
    }

    printf("\r\nUnknown command: %s\r\n", argv[0]);
}


void cmd_help(int argc, char **argv)
{
    printf("Commandes disponibles:\r\n");

    for (int i = 0; i < NB_COMMANDS; i++)
    {
        printf("  %-8s - %s\r\n",
            commands[i].name,
            commands[i].description);
    }
}




void cmd_led(int argc, char **argv)
{
    if (argc < 2)
    {
        printf("Usage : led <on/off/toggle>\r\n");
        return;
    }

    if (strcmp(argv[1], "on") == 0)
    {
        gpio_put(LED_PIN, 1);
    }
    else if (strcmp(argv[1], "off") == 0)
    {
        gpio_put(LED_PIN, 0);
    }
    else if (strcmp(argv[1], "toggle") == 0)
    {
        gpio_xor_mask(1u << LED_PIN);
    }
    else
    {
        printf("Usage : led <on/off/toggle>\r\n");
    }
}


void cmd_gpio(int argc, char **argv)
{   
    if (argc < 3)
    {
        printf("Usage : gpio <pin> <on/off>\r\n");
        return;
    }

    int pin;
    
    if (parse_int(argv[1], &pin) == 0)
    {
        printf("Erreur: pin invalide\r\n");
        return;
    }
    gpio_init(pin);
    gpio_set_dir(pin, GPIO_OUT);

    if (strcmp(argv[2], "on") == 0)
    {
        gpio_put(pin, 1);
    }
    else if (strcmp(argv[2], "off") == 0)
    {
        gpio_put(pin, 0);
    }
    else
    {
        printf("Usage: gpio <pin> <on/off>\r\n");
    }
}