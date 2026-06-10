/**
 * @file    task_led_lento.c
 * @brief   Tarea que controla el parpadeo lento del LED (500ms) y timeout de 5s
 * @author  Ricardo Bárcenas, Daniela Valle
 * 
 * @details Prioridad: 2 | Stack: 2048 bytes
 * 
 * Funcionamiento:
 * - Inicia suspendida (vTaskSuspend en main.c)
 * - Es reanudada por vTaskMonitor cuando se presiona el botón
 * - Activa g_sensorActivo para que la tarea Sensor comience a leer
 * - Parpadea LED cada 500ms durante exactamente 5 segundos
 * - Al expirar el timeout, reanuda vTaskLedRapido y vuelve a suspenderse
 */

#include "task_led_lento.h"
#include "config.h"
#include "driver/gpio.h"
#include <stdio.h>

void vTaskLedLento(void *pvParameters)
{
    bool estado = false;
    TickType_t tiempoInicio;
    const TickType_t timeoutTicks = pdMS_TO_TICKS(5000);
    
    for (;;)
    {
        vTaskSuspend(NULL); // La tarea empieza suspendida y se queda así hasta que la reanuden
        
        //se reanuda la tarea
        printf("[LED_L] Inicio modo LENTO - Timeout 5 segundos\r\n");
        g_sensorActivo = true;      // Activar el sensor
        g_idleMessagePrinted = false; // Resetear flag del idle hook
        tiempoInicio = xTaskGetTickCount();
        
        //Bucle de parpadeo por 5 segundos¿
        while ( (xTaskGetTickCount() - tiempoInicio) < timeoutTicks )
        {
            // Parpadear
            estado = !estado;
            gpio_set_level(LED_GPIO, estado);
            printf("[LED_L] %s tick:%lu\r\n", estado ? "ON" : "OFF", xTaskGetTickCount());
            
            // Esperar 500 ms
            vTaskDelay(pdMS_TO_TICKS(500));
        }
        
        //Timeout alcanzado
        printf("[LED_L] Timeout 5s -> regresando a modo RAPIDO\r\n");
        g_sensorActivo = false;     // Desactivar el sensor
        g_ledRapido = true;         // Cambiar el estado global
        g_botonPres = false;        // Resetear flag del botón
        
        // Reanudar la tarea rápida (que se suspendió a sí misma al presionar el botón)
        vTaskResume(hLedRapido);
        // La tarea vuelve al inicio del for, se encuentra con vTaskSuspend(NULL) y se bloquea
    }
}