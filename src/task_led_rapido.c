/**
 * @file    task_led_rapido.c
 * @brief   Tarea que controla el parpadeo rápido del LED (100ms)
 * @author  Ricardo Bárcenas, Daniela Valle
 * 
 * @details Prioridad: 1 | Stack: 2048 bytes
 * 
 * Funcionamiento:
 * - Parpadea el LED cada 100ms mientras esté en modo rápido
 * - Cuando detecta que g_ledRapido == false (modo lento activado),
 *   se suspende a sí misma usando vTaskSuspend(NULL)
 * - Es reanudada por vTaskLedLento cuando termina el timeout de 5 segundos
 */

#include "task_led_rapido.h"
#include "config.h"
#include "driver/gpio.h"
#include <stdio.h>

void vTaskLedRapido(void *pvParameters)
{
    bool estado = false;
    
    for (;;)
    {
        //Si el boton es presionado, la tarea se suspende
        // La reanudará vTaskLedLento cuando termine el timeout.
        if (!g_ledRapido) // Si g_ledRapido es false  suspender
        {
            printf("[LED_R] Modo lento activado -> suspendiendo tarea RAPIDA\r\n");
            vTaskSuspend(NULL); // Se suspende 
        }
        
        //  modo rápido 
        estado = !estado;
        gpio_set_level(LED_GPIO, estado);
        printf("[LED_R] %s tick:%lu\r\n", estado ? "ON" : "OFF", xTaskGetTickCount());
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}