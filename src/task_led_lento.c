#include "task_led_lento.h"
#include "config.h"
#include "driver/gpio.h"
#include <stdio.h>

void vTaskLedLento(void *pvParameters)
{
    bool estado = false;
    bool timeoutActivo = false;
    TickType_t tiempoInicio = 0;
    const TickType_t timeoutTicks = pdMS_TO_TICKS(5000);
    
    for (;;)
    {
        // Esperar a que se active modo lento
        while (g_ledRapido)
        {
            vTaskSuspend(NULL);
        }
        
        if (!timeoutActivo)
        {
            tiempoInicio = xTaskGetTickCount();
            timeoutActivo = true;
            g_sensorActivo = true;
            printf("[LED_L] Inicio modo LENTO - Timeout 5 segundos\r\n");
        }
        
        estado = !estado;
        gpio_set_level(LED_GPIO, estado);
        
        TickType_t ticksTranscurridos = xTaskGetTickCount() - tiempoInicio;
        int tiempoRestanteMs = pdTICKS_TO_MS(timeoutTicks - ticksTranscurridos);
        if (tiempoRestanteMs < 0) tiempoRestanteMs = 0;
        
        printf("[LED_L] %s tick:%lu t_restante:%dms\r\n",
               estado ? "ON" : "OFF",
               xTaskGetTickCount(), tiempoRestanteMs);
        
        if (ticksTranscurridos >= timeoutTicks)
        {
            printf("[LED_L] Timeout 5s -> regresando a modo RAPIDO\r\n");
            g_ledRapido = true;
            g_sensorActivo = false;
            g_botonPres = false;
            timeoutActivo = false;
            vTaskResume(hLedRapido);
            vTaskSuspend(NULL);
        }
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}