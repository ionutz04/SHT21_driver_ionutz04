/*
 * SHT21 Temperature and Humidity Sensor - Arduino Example
 * 
 * This example demonstrates how to use the SHT21 sensor library
 * with Arduino IDE and compatible boards (ESP32, ESP8266).
 * 
 * Required connections:
 *   SHT21 VCC -> Arduino 3.3V
 *   SHT21 GND -> Arduino GND
 *   SHT21 SDA -> Arduino GPIO21 (ESP32) or GPIO4 (ESP8266)
 *   SHT21 SCL -> Arduino GPIO22 (ESP32) or GPIO5 (ESP8266)
 * 
 * Install: Sketch -> Include Library -> Manage Libraries
 * Search for "SHT21 Temperature and Humidity Sensor"
 */

#include "sht21.h"
#include "Wire.h"

// I2C pin configuration (adjust for your board)
#define SDA_PIN 21  // GPIO21 on ESP32, GPIO4 on ESP8266
#define SCL_PIN 22  // GPIO22 on ESP32, GPIO5 on ESP8266

// SHT21 sensor address
#define SHT21_ADDRESS 0x40

// Read interval (milliseconds)
#define READ_INTERVAL 2000

// Sensor data structure
sht21_measurements_t sensor_data;

/**
 * @brief Initialize serial communication and I2C
 */
void setup() {
    // Initialize serial for debugging (9600 or 115200 baud)
    Serial.begin(115200);
    delay(100);
    
    Serial.println("\n\n================================");
    Serial.println("SHT21 Temperature/Humidity Sensor");
    Serial.println("Arduino Example v1.0");
    Serial.println("================================");

    // Initialize I2C bus
    Serial.print("Initializing I2C (SDA=GPIO");
    Serial.print(SDA_PIN);
    Serial.print(", SCL=GPIO");
    Serial.print(SCL_PIN);
    Serial.println(")...");
    
    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(100000);  // 100kHz I2C clock
    
    delay(100);

    // Initialize SHT21 sensor
    Serial.print("Initializing SHT21 sensor (I2C address 0x");
    Serial.print(SHT21_ADDRESS, HEX);
    Serial.println(")...");
    
    // Convert timeout to FreeRTOS ticks (100ms)
    TickType_t timeout_ticks = 100 / portTICK_PERIOD_MS;
    
    esp_err_t err = sht21_init(I2C_NUM_0, SHT21_ADDRESS, timeout_ticks);
    
    if (err == ESP_OK) {
        Serial.println("✓ SHT21 initialized successfully!");
        Serial.println("================================");
        Serial.println("Temperature (°C) | Humidity (%)");
        Serial.println("================================");
    } else {
        Serial.println("✗ Failed to initialize SHT21!");
        Serial.print("  Error code: 0x");
        Serial.println(err, HEX);
        Serial.println("  Check:");
        Serial.println("  - I2C wiring (SDA/SCL)");
        Serial.println("  - Power supply (3.3V)");
        
        // Halt execution
        while (1) {
            delay(1000);
        }
    }
}

/**
 * @brief Main loop - read sensor data periodically
 */
void loop() {
    // Read sensor data
    esp_err_t err = sht21_read(&sensor_data);
    
    if (err == ESP_OK) {
        // Display temperature with 2 decimal places
        Serial.print(sensor_data.temperature);
        Serial.print("°C            | ");
        
        // Display humidity with 2 decimal places
        Serial.print(sensor_data.humidity);
        Serial.println("%");
        
    } else {
        // Error occurred
        Serial.print("✗ Error reading sensor (0x");
        Serial.print(err, HEX);
        Serial.println(")");
    }
    
    // Wait before next read
    delay(READ_INTERVAL);
}

/*
 * Troubleshooting Tips:
 * 
 * 1. "SHT21 address not found!" on initialization:
 *    - Check I2C wiring (especially SDA and SCL)
 *    - Verify 4.7kΩ-10kΩ pull-up resistors are installed
 *    - Confirm power supply voltage is 3.3V
 *    - Use I2C scanner to find sensor address:
 *      https://github.com/jrowberg/i2cdevlib/tree/master/Arduino/MPU6050/examples/I2CScanner
 * 
 * 2. Incorrect temperature/humidity readings:
 *    - Ensure at least 50ms delay between reads
 *    - Check sensor is not exposed to strong EMI
 *    - Verify stable 3.3V power supply
 * 
 * 3. I2C communication timeouts:
 *    - Reduce I2C speed to 50kHz if using long wires
 *    - Check for bus contention with other I2C devices
 *    - Verify no pull-ups are missing
 * 
 * 4. Serial monitor not showing output:
 *    - Check board selection in Tools menu
 *    - Verify serial baud rate (115200)
 *    - Ensure USB cable is connected and recognized
 */
