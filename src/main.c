#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_heap_caps.h"
#include "esp_adc/adc_oneshot.h"

// ==================== PINES ====================
#define LED_GPIO         2
#define BOTON_GPIO       0
#define POTENCIOMETRO_GPIO 34

// ==================== VARIABLES====================
volatile bool g_ledRapido = true;      
volatile bool g_botonPres = false;   
volatile bool g_sensorActivo = false;

// ==================== HANDLES ====================
TaskHandle_t hLedRapido = NULL;
TaskHandle_t hLedLento = NULL;
TaskHandle_t hSensor = NULL;
TaskHandle_t hMonitor = NULL;

// Handle ADC
adc_oneshot_unit_handle_t adc_handle = NULL;

// ====================  LED RAPIDO ====================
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

// ====================LED LENTO ===================
void vTaskLedLento(void *pvParameters)
{
    bool estado = false;
    bool timeoutActivo = false;
    TickType_t tiempoInicio = 0;
    const TickType_t timeoutTicks = pdMS_TO_TICKS(5000);
    
    for (;;)
    {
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
        
        // Calcular tiempo restante en ms
        TickType_t ticksTranscurridos = xTaskGetTickCount() - tiempoInicio;
        int tiempoRestanteMs = pdTICKS_TO_MS(timeoutTicks - ticksTranscurridos);
        if (tiempoRestanteMs < 0) tiempoRestanteMs = 0;
        
        printf("[LED_L] %s tick:%lu t_restante:%dms\r\n",
               estado ? "ON" : "OFF",
               xTaskGetTickCount(), tiempoRestanteMs);
        
        // Timeout de 5 segundos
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

// ====================SENSOR====================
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

// ==================== MONITOR ====================
void vTaskMonitor(void *pvParameters)
{
    int boton_anterior = 1;
    
    for (;;)
    {
        int boton_actual = gpio_get_level(BOTON_GPIO);
        
        // Detectar flanco descendente
        if (boton_actual == 0 && boton_anterior == 1)
        {
            printf("\r\n[MON] *** BOTON PRESIONADO *** tick:%lu\r\n",
                   xTaskGetTickCount());
            
            if (g_ledRapido) 
            {
                g_botonPres = true;      // Activar flag
                g_ledRapido = false;     // Cambiar a modo lento
                vTaskResume(hLedLento);
            }
        }
        
        boton_anterior = boton_actual;
        
        // Reporte cada segundo 
        printf("[MON] Heap libre: %lu bytes\r\n", esp_get_free_heap_size());
        printf("[MON] Stack R:%u L:%u S:%u words\r\n",
               uxTaskGetStackHighWaterMark(hLedRapido) / 4,
               uxTaskGetStackHighWaterMark(hLedLento) / 4,
               uxTaskGetStackHighWaterMark(hSensor) / 4);
        
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

// ==================== IDLE HOOK ====================
void vApplicationIdleHook(void)
{
    static TickType_t lastTime = 0;
    TickType_t now = xTaskGetTickCount();
    
    // Imprimir cada 2 segundos cuando todas las tareas están bloqueadas
    if ((now - lastTime) > pdMS_TO_TICKS(2000))
    {
        printf("[IDLE] CPU libre - esperando evento de boton\r\n");
        lastTime = now;
    }
}

// ==================== app_main ====================
void app_main(void)
{
    printf("\r\n=== Practica 1 FreeRTOS - Modo RAPIDO activo ===\r\n");
    vTaskDelay(pdMS_TO_TICKS(1000));
    
    // Configurar GPIOs
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << LED_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf);
    
    io_conf.pin_bit_mask = (1ULL << BOTON_GPIO);
    io_conf.mode = GPIO_MODE_INPUT;
    io_conf.pull_up_en = GPIO_PULLUP_ENABLE;
    io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    gpio_config(&io_conf);
    
    // Configurar ADC (UNA SOLA VEZ, handle global)
    adc_oneshot_unit_init_cfg_t init_cfg = {
        .unit_id = ADC_UNIT_1,
    };
    adc_oneshot_new_unit(&init_cfg, &adc_handle);
    
    adc_oneshot_chan_cfg_t config = {
        .bitwidth = ADC_BITWIDTH_12,
        .atten = ADC_ATTEN_DB_12,
    };
    adc_oneshot_config_channel(adc_handle, ADC_CHANNEL_6, &config);
    
    // Crear tareas
    xTaskCreate(vTaskLedRapido, "LedRapido", 2048, NULL, 1, &hLedRapido);
    xTaskCreate(vTaskLedLento, "LedLento", 2048, NULL, 2, &hLedLento);
    xTaskCreate(vTaskSensor, "Sensor", 2048, NULL, 3, &hSensor);
    xTaskCreate(vTaskMonitor, "Monitor", 3072, NULL, 4, &hMonitor);
    
    // Iniciar con LED lento suspendido
    vTaskSuspend(hLedLento);
    
    // Loop principal vacío
    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}