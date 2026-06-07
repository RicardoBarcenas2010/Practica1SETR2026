#include "task_led_rapido.h"
#include "config.h"
#include "driver/gpio.h"
#include <stdio.h>

void vTaskLedRapido(void *pvParameters)
{
    bool estado = false;
    
    for (;;)
    {
        if (g_botonPres)
        {
            printf("[LED_R] Boton detectado -> suspendiendo tarea RAPIDA\r\n");
            vTaskSuspend(NULL);
        }
        
        estado = !estado;
        gpio_set_level(LED_GPIO, estado);
        printf("[LED_R] %s tick:%lu\r\n",
              estado ? "ON" : "OFF",
              xTaskGetTickCount());
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}