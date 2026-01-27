# SHT21 Arduino Library - Files Description

This directory contains a complete Arduino and ESP-IDF compatible library for the SHT21 Temperature and Humidity Sensor.

## Directory Structure

```
sht21/
├── sht21.h                      # Main header file with API definitions
├── sht21.c                      # Core implementation
├── CMakeLists.txt               # ESP-IDF component configuration
├── library.json                 # Arduino Library Manager metadata
├── keywords.txt                 # Arduino IDE syntax highlighting
├── README.md                    # Comprehensive documentation
├── LICENSE                      # MIT License
└── examples/
    ├── arduino_example.ino      # Arduino IDE example sketch
    └── esp_idf_example.c        # ESP-IDF example application
```

## File Descriptions

### Core Files

- **sht21.h**: Main library header containing:
  - `sht21_measurements_t` - Data structure for temperature and humidity
  - `sht21_init()` - Initialization function
  - `sht21_read()` - Sensor read function

- **sht21.c**: Implementation file with:
  - I2C communication routines
  - Temperature/humidity conversion formulas
  - CRC validation logic
  - Error handling

### Configuration Files

- **CMakeLists.txt**: ESP-IDF build configuration
  - Registers component
  - Defines dependencies (driver)
  - Sets include paths

- **library.json**: Arduino Library Manager metadata
  - Library name and version
  - Author information
  - Supported platforms (ESP32, ESP8266)
  - Supported frameworks (ESP-IDF, Arduino)
  - Keywords for library discovery

- **keywords.txt**: Arduino IDE syntax highlighting rules
  - Function name highlighting
  - Data type highlighting
  - Constant highlighting

### Documentation

- **README.md**: Complete documentation including:
  - Features and capabilities
  - Hardware requirements and pin connections
  - Installation instructions (Arduino IDE + ESP-IDF)
  - Full API reference
  - Usage examples for both frameworks
  - Troubleshooting guide
  - Technical specifications

### Examples

- **examples/arduino_example.ino**: 
  - Complete Arduino sketch for ESP32
  - Serial output demonstration
  - Error handling and troubleshooting tips
  - Pin configuration for easy customization

- **examples/esp_idf_example.c**:
  - Full ESP-IDF application
  - I2C master configuration
  - Proper task delay handling
  - Logging and error reporting

## Quick Start

### For Arduino IDE:
1. Install library via Library Manager
2. Open: File → Examples → SHT21 Temperature and Humidity Sensor → arduino_example
3. Configure pins (default: SDA=21, SCL=22)
4. Upload and monitor

### For ESP-IDF:
1. Copy sht21 folder to `components/`
2. Include in CMakeLists.txt: `REQUIRES driver sht21`
3. Include header: `#include "sht21.h"`
4. Initialize I2C and sensor
5. Call `sht21_read()` in loop
6. Be sure to enable the pullup resistors from the processor registers such that the communicaiton to be configured properly.

## Support

- Check README.md for detailed documentation
- Review examples for usage patterns
- See troubleshooting section in README for common issues

## License

MIT License - See LICENSE file for complete terms
