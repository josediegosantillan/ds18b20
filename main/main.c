#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_err.h"

#include "onewire_bus.h"
#include "ds18b20.h"

#define TAG "DS18B20"
#define ONEWIRE_GPIO 32

void app_main(void)
{
    /* ===== BUS 1-WIRE ===== */
    onewire_bus_handle_t bus;
    onewire_bus_config_t bus_config = {
        .bus_gpio_num = ONEWIRE_GPIO
    };
    onewire_bus_rmt_config_t rmt_config = {
        .max_rx_bytes = 10  // suficiente para comandos DS18B20
    };

    ESP_ERROR_CHECK(
        onewire_new_bus_rmt(&bus_config, &rmt_config, &bus)
    );

    ESP_LOGI(TAG, "Bus 1-Wire iniciado");

    /* ===== DS18B20 ===== */
    ds18b20_device_handle_t sensor;
    ds18b20_config_t sensor_cfg = {};

    ESP_ERROR_CHECK(
        ds18b20_new_single_device(bus, &sensor_cfg, &sensor)
    );

    // Configurar resolución de 12 bits
    ESP_ERROR_CHECK(
        ds18b20_set_resolution(sensor, DS18B20_RESOLUTION_12B)
    );

    ESP_LOGI(TAG, "DS18B20 detectado");

    while (1) {
        float temp = 0;
        esp_err_t ret;

        // 1. Disparar conversión
        ret = ds18b20_trigger_temperature_conversion(sensor);
        if (ret == ESP_OK) {
            // 2. Esperar a que termine la conversión (750ms es el máximo para 12 bits)
            vTaskDelay(pdMS_TO_TICKS(800));

            // 3. Leer temperatura
            ret = ds18b20_get_temperature(sensor, &temp);
            if (ret == ESP_OK) {
                ESP_LOGI(TAG, "Temperatura: %.2f °C", temp);
            } else {
                ESP_LOGE(TAG, "Error al leer temperatura: %s", esp_err_to_name(ret));
            }
        } else {
            ESP_LOGE(TAG, "Error al disparar conversión: %s", esp_err_to_name(ret));
        }

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
