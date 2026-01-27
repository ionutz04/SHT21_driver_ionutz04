#include <driver/i2c.h>
#include <driver/gpio.h>
#include <esp_log.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include "sht21.h"

static const i2c_port_t  I2C_MASTER_PORT      = I2C_NUM_0;
static const gpio_num_t  I2C_MASTER_SDA_GPIO  = GPIO_NUM_21;
static const gpio_num_t  I2C_MASTER_SCL_GPIO  = GPIO_NUM_22;
static const uint32_t    I2C_MASTER_FREQ_HZ   = 100000;  // not 100e3

static const uint8_t addr = 0x40;

static const TickType_t timeout = pdMS_TO_TICKS(50);

typedef struct{
    float temperature;
    float humidity;
}Measurements;


static void init_i2c(){
    i2c_config_t i2c_config = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_MASTER_SDA_GPIO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_io_num = I2C_MASTER_SCL_GPIO,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = I2C_MASTER_FREQ_HZ
    };

    esp_err_t err = i2c_param_config(I2C_MASTER_PORT, &i2c_config);
    if(err != ESP_OK){
        ESP_LOGE("I2C-init", "i2c_param_config failed: %d", err);
        while(1){
            vTaskDelay(pdMS_TO_TICKS(1000));    
        }
    }
    err = i2c_driver_install(
        I2C_MASTER_PORT,
        i2c_config.mode,
        0,
        0,
        0
    );
    if(err != ESP_OK){
        ESP_LOGE("I2C-driver-install", "i2c-driver-install failed: %d", err);
        while(1){
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
}

static void sht21_driver_task(void* pvParameters){
    (void) pvParameters;

    sht21_measurements_t meas;

    while(1){
        esp_err_t err = sht21_read(&meas);
        if(err != ESP_OK){
            ESP_LOGE("SHT21_TASK", "sht_read failed %d", err);
        }
        if(err == ESP_OK){
            ESP_LOGI("SHT21_TASK", "temperature = %.2f ; humidity = %.2f", meas.temperature, meas.humidity);
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void app_main(void){
    init_i2c();
    
    if(sht21_init(I2C_MASTER_PORT, addr, timeout) != ESP_OK){
        ESP_LOGE("MAIN", "SHT21 init failed");
        while(1){
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
    xTaskCreate(sht21_driver_task, "sht21_driver", 4096, NULL, 5, NULL);
}
