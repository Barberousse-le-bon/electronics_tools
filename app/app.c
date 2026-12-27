#include "app.h"

#include <stdio.h>
#include "pico/stdlib.h"


void app_init(void){
    stdio_init_all();
    gpio_init(15);
    gpio_init(20);
    gpio_set_dir(15, GPIO_OUT);
    gpio_set_dir(20, GPIO_IN);
}

void app_process(void){
        gpio_put(15, 1);
        sleep_ms(500);
        gpio_put(15, 0);
        sleep_ms(500);
        printf("val %d\r\n", gpio_get(20));
}