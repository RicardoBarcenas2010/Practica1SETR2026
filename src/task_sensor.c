/**
 * @file    task_sensor.c
 * @brief   Tarea que lee el potenciómetro por ADC y reporta por UART
 * @author  Ricardo Bárcenas, Daniela Valle
 * 
 * @details Prioridad: 3 | Stack: 2048 bytes
 * 
 * Funcionamiento:
 * - Se ejecuta cada 300ms (vTaskDelay)
 * - Solo realiza la lectura si g_sensorActivo == true (modo lento activo)
 * - Lee el valor ADC de 12 bits del GPIO34
 * - Convierte el valor crudo a voltaje (0-3.3V)
 * - Imprime por UART
 */

 
#include "config.h"
#include <stdio.h>

void vTaskSensor(void *pvParameters)
{
    int adc_raw;
    
    for (;;)
    {
        if (g_sensorActivo)
        {
            adc_oneshot_read(adc_handle, ADC_CHANNEL_6, &adc_raw);
            float voltaje = (adc_raw * 3.3f) / 4095.0f;
            
            printf("[SENS] ADC raw:%4d %.2fV tick:%lu\r\n",
                   adc_raw, voltaje, xTaskGetTickCount());
        }
        
        vTaskDelay(pdMS_TO_TICKS(300));
    }
}