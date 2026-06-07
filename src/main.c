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
    static TickType_t lastTime = 0;
    TickType_t now = xTaskGetTickCount();
    
    if ((now - lastTime) > pdMS_TO_TICKS(2000))
    {
        printf("[IDLE] CPU libre - esperando evento de boton\r\n");
        lastTime = now;
    }
}

void app_main(void)
{
    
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