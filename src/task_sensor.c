#include "task_sensor.h"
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