# SHT21 Temperature and Humidity Sensor Driver

A robust, production-ready driver library for the **SHT21** digital temperature and humidity sensor from Sensirion. Supports both **ESP-IDF** and **Arduino** frameworks with full I2C communication but the initialization of the i2c in the arduino needs to be done by the esp-idf way.

## Features

-  High accuracy temperature and humidity measurements
-  Native ESP-IDF component support
-  Arduino IDE and PlatformIO compatibility
-  Full I2C error handling and diagnostics
-  Non-blocking sensor reads
-  Temperature range: -40°C to +125°C
-  Humidity range: 0% to 100% RH
-  CRC checksum validation

## Hardware Requirements

- **ESP32** or **ESP8266** microcontroller
- **SHT21** sensor module
- I2C pull-up resistors (typically 4.7kΩ - 10kΩ)
- 3.3V power supply

## Pin Connections

| SHT21 Pin | ESP32 Pin |
|-----------|-----------|
| VCC       | 3.3V      |
| GND       | GND       |
| SDA       | GPIO21*   |
| SCL       | GPIO22*   |

*Default pins. Can be reconfigured via initialization parameters.

## Installation

### Arduino IDE / PlatformIO

1. **Arduino IDE**: Sketch → Include Library → Manage Libraries
2. Search for "SHT21 Temperature and Humidity Sensor"
3. Click Install

Or manually:
```bash
git clone https://github.com/ionutz04/SHT21_driver_ionutz04 ~/Arduino/libraries/SHT21
```

### ESP-IDF

Add to your project's `components/` directory:
```bash
cp -r sht21 ~/your_project/components/
```

Update `CMakeLists.txt`:
```cmake
REQUIRES driver sht21
```

## API Reference

### Initialization

```c
esp_err_t sht21_init(i2c_port_t port, uint8_t addr, TickType_t timeout);
```

**Parameters:**
- `port`: I2C port (I2C_NUM_0 or I2C_NUM_1)
- `addr`: SHT21 I2C address (default: 0x40)
- `timeout`: I2C timeout in ticks (e.g., 100 / portTICK_PERIOD_MS for 100ms)

**Returns:** `ESP_OK` on success, error code otherwise

### Read Sensor Data

```c
esp_err_t sht21_read(sht21_measurements_t *out);
```

**Parameters:**
- `out`: Pointer to structure receiving measurements

**Returns:** `ESP_OK` on success, error code otherwise

**Data Structure:**
```c
typedef struct{
    float temperature;  // in °C
    float humidity;     // in % RH
}sht21_measurements_t;
```

## Usage Examples

### Arduino Example

```cpp
#include "sht21.h"

void setup() {
    Serial.begin(115200);
    
    // Initialize I2C on default pins (GPIO21=SDA, GPIO22=SCL)
    Wire.begin(21, 22);
    
    // Initialize SHT21 sensor on I2C address 0x40
    if (sht21_init(I2C_NUM_0, 0x40, 100 / portTICK_PERIOD_MS) != ESP_OK) {
        Serial.println("Failed to initialize SHT21!");
        return;
    }
    Serial.println("SHT21 initialized successfully!");
}

void loop() {
    sht21_measurements_t measurements;
    
    if (sht21_read(&measurements) == ESP_OK) {
        Serial.print("Temperature: ");
        Serial.print(measurements.temperature);
        Serial.println(" °C");
        
        Serial.print("Humidity: ");
        Serial.print(measurements.humidity);
        Serial.println(" %");
    } else {
        Serial.println("Error reading sensor!");
    }
    
    delay(2000);  // Read every 2 seconds
}
```

### ESP-IDF Example

```c
#include "sht21.h"
#include "esp_log.h"
#include "driver/i2c.h"

static const char* TAG = "MAIN";

void app_main(void) {
    // Configure I2C
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = GPIO_NUM_21,
        .scl_io_num = GPIO_NUM_22,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = 100000,
    };
    
    i2c_param_config(I2C_NUM_0, &conf);
    i2c_driver_install(I2C_NUM_0, conf.mode, 0, 0, 0);
    
    // Initialize SHT21
    if (sht21_init(I2C_NUM_0, 0x40, 100 / portTICK_PERIOD_MS) != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize SHT21!");
        return;
    }
    
    ESP_LOGI(TAG, "SHT21 initialized successfully!");
    
    while (1) {
        sht21_measurements_t measurements;
        
        if (sht21_read(&measurements) == ESP_OK) {
            ESP_LOGI(TAG, "Temperature: %.2f °C, Humidity: %.2f %%",
                     measurements.temperature, measurements.humidity);
        } else {
            ESP_LOGE(TAG, "Error reading sensor!");
        }
        
        vTaskDelay(2000 / portTICK_PERIOD_MS);
    }
}
```

## Sensor Commands

| Command | Code  | Description              |
|---------|-------|--------------------------|
| TEMP    | 0xF3  | Trigger temperature measurement |
| HUMIDITY| 0xF5  | Trigger humidity measurement    |
| RESET   | 0xFE  | Soft reset sensor        |

## Troubleshooting

### "SHT21 address not found!"
- Check I2C wiring (SDA/SCL connections)
- Verify pull-up resistors are installed
- Confirm sensor power supply (3.3V)
- Check I2C port configuration

### Incorrect readings
- Ensure minimum 50ms delay between temperature and humidity reads
- Verify sensor calibration
- Check for electromagnetic interference
- Ensure stable power supply

### I2C Communication Errors
- Verify I2C clock speed (100kHz recommended)
- Check for bus conflicts
- Reduce I2C speed if using long wires
- Check CRC checksums in sensor output

## Technical Specifications

| Parameter | Value |
|-----------|-------|
| I2C Address | 0x40 |
| Supply Voltage | 2.4V - 5.5V |
| Operating Temperature | -40°C to +125°C |
| Humidity Range | 0% to 100% RH |
| Response Time | ~30ms (temperature), ~80ms (humidity) |
| Typical Power Consumption | <1.5mW |

## License

MIT License - See LICENSE file for details

## Support

For issues, feature requests, or contributions, please visit:
https://github.com/ionutz04/SHT21_driver_ionutz04/issues

## Changelog

### v1.0.0 (2026-01-27)
- Initial release
- ESP-IDF and Arduino support
- Full I2C communication
- Error handling and logging
