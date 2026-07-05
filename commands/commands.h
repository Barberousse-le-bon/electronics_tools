#ifndef COMMANDS_H

#include <stdint.h>

#define MAX_ARGS 5
#define MAX_CMD_LEN 16
#define LED_PIN 15

typedef void (*cmd_func_t)(int argc, char **argv);

typedef struct {
    const char *name;          // name
    const char *description;   // descrption
    cmd_func_t function;       // call function
} command_t;



int parse_args(char *line, char **argv);
void trim(char *s);
uint8_t parse_int(const char *str, int *out);
void execute_command(char *line);

void cmd_help(int argc, char **argv);
void cmd_led(int argc, char **argv);
void cmd_gpio(int argc, char **argv);



#define NB_COMMANDS (sizeof(commands) / sizeof(commands[0]))


#endif /*COMMANDS_H*/