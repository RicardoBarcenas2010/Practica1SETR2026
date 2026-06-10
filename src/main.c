/**
 * @file    main.c
 * @brief   Archivo principal - Configuración inicial, creación de tareas e Idle Hook
 * @author  Ricardo Bárcenas, Daniela Valle
 * 
 * @details Este archivo contiene la función app_main() que inicializa el hardware
 *          (GPIO, ADC), crea las 4 tareas del sistema y configura el Idle Hook.
 *          El Idle Hook se ejecuta cuando el CPU está libre y demuestra el
 *          concepto de tiempo de inactividad del sistema.
 * 
 * @note    Prioridades asignadas:
 *          - LedRapido: 1 (más baja)
 *          - LedLento:  2
 *          - Sensor:    3
 *          - Monitor:   4 (más alta)
 */

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "task_led_rapido.h"
#include "task_led_lento.h"
#include "task_sensor.h"
#include "task_monitor.h"
#include "config.h"

// ==================== IDLE====================
void vApplicationIdleHook(void)
{
       if (!g_idleMessagePrinted) {
        printf("[IDLE] CPU libre - esperando evento de boton\r\n");
        g_idleMessagePrinted = true;
    }
}

void app_main(void)
{

    //Verificar que el sistema esta iniciado, FreeRTOS compile y que UART envie mensaje de prueba desde setup()
     printf("\n Practica 1 \n");
    printf("Sistema iniciado.\n");
    
    init_gpio();
    init_adc();

    
    // Crear tareas
    xTaskCreate(vTaskLedRapido, "LedRapido", 2048, NULL, 1, &hLedRapido);
    xTaskCreate(vTaskLedLento, "LedLento", 2048, NULL, 2, &hLedLento);
    xTaskCreate(vTaskSensor, "Sensor", 2048, NULL, 3, &hSensor);
    xTaskCreate(vTaskMonitor, "Monitor", 3072, NULL, 4, &hMonitor);
    
    // Iniciar con LED lento suspendido
    vTaskSuspend(hLedLento);
    
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}