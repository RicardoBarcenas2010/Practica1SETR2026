/**
 * @file    config.h
 * @brief   Configuración global del sistema - Pines, variables y handles
 * @author  Ricardo Bárcenas, Daniela Valle
 * 
 * @details Este archivo define los pines GPIO utilizados (LED=2, BOTON=0, ADC=34),
 *          declara las variables compartidas volátiles que se usan para la
 *          comunicación entre tareas, los handles de las tareas y los prototipos
 *          de funciones de inicialización.
 * 
 */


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
extern volatile bool g_idleMessagePrinted;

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