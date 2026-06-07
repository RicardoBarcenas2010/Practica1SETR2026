#include "task_monitor.h"
#include "config.h"
#include "driver/gpio.h"
#include "esp_heap_caps.h"
#include <stdio.h>

void vTaskMonitor(void *pvParameters)
{
    int boton_anterior = 1;
    
    for (;;)
    {
        int boton_actual = gpio_get_level(BOTON_GPIO);
        
        // Detectar botón presionado
        if (boton_actual == 0 && boton_anterior == 1)
        {
            printf("\r\n[MON] *** BOTON PRESIONADO *** tick:%lu\r\n",
                   xTaskGetTickCount());
            
            if (g_ledRapido)
            {
                g_botonPres = true;
                g_ledRapido = false;
                vTaskResume(hLedLento);
            }
        }
        
        boton_anterior = boton_actual;
        
        printf("[MON] Heap libre: %lu bytes\r\n", esp_get_free_heap_size());
        printf("[MON] Stack R:%u L:%u S:%u words\r\n",
               uxTaskGetStackHighWaterMark(hLedRapido),
               uxTaskGetStackHighWaterMark(hLedLento),
               uxTaskGetStackHighWaterMark(hSensor));
        
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}