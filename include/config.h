#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_adc/adc_oneshot.h"

// ==================== PINES ====================
#define LED_GPIO         2
#define BOTON_GPIO       0
#define POTENCIOMETRO_GPIO 34

// ==================== VARIABLES ===================
extern volatile bool g_ledRapido;
extern volatile bool g_botonPres;
extern volatile bool g_sensorActivo;

// ==================== HANDLES ====================
extern TaskHandle_t hLedRapido;
extern TaskHandle_t hLedLento;
extern TaskHandle_t hSensor;
extern TaskHandle_t hMonitor;

// ==================== ADC ====================
extern adc_oneshot_unit_handle_t adc_handle;

// ==================== PROTOTIPOS====================
void init_gpio(void);
void init_adc(void);

#endif