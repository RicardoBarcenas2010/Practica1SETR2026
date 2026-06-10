/**
 * @file    config.c
 * @brief   Implementación de inicialización de hardware y definición de variables
 * @author  Ricardo Bárcenas, Daniela Valle
 * 
 * @details Este archivo contiene la definición de las variables globales
 *          (g_ledRapido, g_botonPres, g_sensorActivo, g_idleMessagePrinted),
 *          los handles de las tareas y las funciones init_gpio() e init_adc()
 *          que configuran el LED, el botón y el ADC para el potenciómetro.
 */


#include "config.h"
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"

// ==================== DEFINICIÓN DE VARIABLES ====================
volatile bool g_ledRapido = true;
volatile bool g_botonPres = false;
volatile bool g_sensorActivo = false;
volatile bool g_idleMessagePrinted = false;

TaskHandle_t hLedRapido = NULL;
TaskHandle_t hLedLento = NULL;
TaskHandle_t hSensor = NULL;
TaskHandle_t hMonitor = NULL;

adc_oneshot_unit_handle_t adc_handle = NULL;

// ==================== INICIALIZACIÓN GPIO ====================
void init_gpio(void)
{
    // Configurar LED como salida
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << LED_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf);
    
    // Configurar botón como entrada con pull-up
    io_conf.pin_bit_mask = (1ULL << BOTON_GPIO);
    io_conf.mode = GPIO_MODE_INPUT;
    io_conf.pull_up_en = GPIO_PULLUP_ENABLE;
    io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    gpio_config(&io_conf);
}

// ==================== INICIALIZACIÓN ADC ====================
void init_adc(void)
{
    adc_oneshot_unit_init_cfg_t init_cfg = {
        .unit_id = ADC_UNIT_1,
    };
    adc_oneshot_new_unit(&init_cfg, &adc_handle);
    
    adc_oneshot_chan_cfg_t config = {
        .bitwidth = ADC_BITWIDTH_12,
        .atten = ADC_ATTEN_DB_12,
    };
    adc_oneshot_config_channel(adc_handle, ADC_CHANNEL_6, &config);
}