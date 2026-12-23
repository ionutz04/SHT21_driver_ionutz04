#ifndef SHT21_C
#define SHT21_C

#include "sht21.h"
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

static i2c_port_t s_port;
static uint8_t s_addr;
static TickType_t s_timeout;
static const char* TAG = "SHT21";

static esp_err_t i2c_master_probe(i2c_port_t port, uint8_t addr, TickType_t timeout_ticks){
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();

    i2c_master_start(cmd);

    i2c_master_write_byte(cmd, (addr<<1) | I2C_MASTER_WRITE, true);

    i2c_master_stop(cmd);

    esp_err_t err = i2c_master_cmd_begin(port, cmd, timeout_ticks);
    i2c_cmd_link_delete(cmd);
    return err;
}

esp_err_t sht21_init(i2c_port_t port, uint8_t addr, TickType_t timeout){
    s_port = port;
    s_addr = addr;
    s_timeout = timeout;

    esp_err_t find_address = i2c_master_probe(s_port, s_addr, s_timeout);

    if(find_address != ESP_OK){
        ESP_LOGE(TAG, "SHT21 address not found!");
        return ESP_FAIL;
    }

    return ESP_OK;
}

static esp_err_t sht_write_cmd(uint8_t cmd){
    i2c_cmd_handle_t h= i2c_cmd_link_create();

    i2c_master_start(h);

    i2c_master_write_byte(h, (s_addr<<1) | I2C_MASTER_WRITE, true);
    i2c_master_write_byte(h, cmd, true);

    i2c_master_stop(h);

    esp_err_t err = i2c_master_cmd_begin(s_port, h, s_timeout);
    i2c_cmd_link_delete(h);
    return err;
}

static esp_err_t sht21_read_raw(uint8_t* buf, size_t len){
    i2c_cmd_handle_t h = i2c_cmd_link_create();
    i2c_master_start(h);
    i2c_master_write_byte(h, (s_addr<<1) | I2C_MASTER_READ, true);

    for(size_t i = 0; i < len; i ++){
        i2c_master_read_byte(h, &buf[i], (i == len-1)?I2C_MASTER_NACK:I2C_MASTER_ACK);
    }

    i2c_master_stop(h);
    esp_err_t err = i2c_master_cmd_begin(s_port, h, s_timeout);
    i2c_cmd_link_delete(h);
    return err;
}

static float sht21_convert_temp(uint16_t raw){
    return -46.85 + 175.72 * ((float)raw / (1<<16));
}


static float sht21_convert_hum(uint16_t raw){
    return -6 + 125 * ((float)raw/(float)(1<<16));
}

esp_err_t sht21_read(sht21_measurements_t* out){
    if(out == NULL){
        return ESP_ERR_INVALID_ARG;
    }
    uint8_t buff[3];
    size_t len = 3;
    uint16_t raw;
    esp_err_t sht_send_temp_addr = sht_write_cmd(0xf3);
    if(sht_send_temp_addr != ESP_OK){
        ESP_LOGE(TAG, "Error sending the temperature cmd to sht21: %d", sht_send_temp_addr);
        return sht_send_temp_addr;
    }
    vTaskDelay(s_timeout);
    esp_err_t sht_recive_temp = sht21_read_raw(buff, len);
    if(sht_recive_temp != ESP_OK){
        ESP_LOGE(TAG, "Error on reciving the data from sht21 about temperature: %d", sht_recive_temp);
        return sht_recive_temp;
    }
    raw = (buff[0]<<8) | buff[1];
    float temperature = sht21_convert_temp(raw);

    esp_err_t sht_send_hum_addr = sht_write_cmd(0xf5);
    if(sht_send_hum_addr != ESP_OK){
        ESP_LOGE(TAG, "Error sending the humidity cmd to sht21: %d", sht_send_hum_addr);
        return sht_send_hum_addr;
    }
    vTaskDelay(s_timeout);
    esp_err_t sht_recive_hum = sht21_read_raw(buff, len);
    if(sht_recive_hum != ESP_OK){
        ESP_LOGE(TAG, "Error on reciving the data from sht21 about himidity: %d", sht_recive_hum);
        return sht_recive_hum;
    }
    raw = (buff[0]<<8) | buff[1];
    float humidity = sht21_convert_hum(raw);

    out->humidity = humidity;
    out->temperature = temperature;
    return ESP_OK;
}

#endif