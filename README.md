# STM32F0 UART DMA Driver with LCD Display

A comprehensive UART driver implementation with DMA (Direct Memory Access) support for STM32F091RC microcontroller, featuring an I2C LCD display driver for real-time status monitoring and data logging capabilities.

## Overview

This project demonstrates efficient UART communication using DMA for the STM32F0 series microcontroller. It includes:

- **UART DMA Driver**: Non-blocking UART transmission using DMA for efficient data transfer
- **LCD I2C Driver**: 20x4 character LCD display driver with PCF8574 I2C expander
- **Data Logging**: Built-in logging functions for info, warning, error, and sensor data
- **Demo Application**: Complete example showing various logging modes and LCD animations

## Features

### UART DMA Driver
- ✅ Non-blocking DMA-based transmission
- ✅ Circular buffer support
- ✅ Printf-style formatted output
- ✅ Multiple logging levels (INFO, WARNING, ERROR, DATA)
- ✅ Automatic busy state management
- ✅ Configurable buffer sizes

### LCD I2C Driver
- ✅ Support for 20x4 character LCD displays
- ✅ I2C interface using PCF8574 expander
- ✅ Custom character support
- ✅ Animation functions (arrows, spinners, progress bars)
- ✅ Cursor positioning and text formatting
- ✅ Backlight control
- ✅ Box drawing and separator utilities

## Hardware Requirements

- **Microcontroller**: STM32F091RC (or compatible STM32F0 series)
- **LCD Display**: 20x4 I2C LCD with PCF8574 backpack
- **Debugger/Programmer**: ST-Link V2 or compatible
- **Serial Terminal**: For viewing UART output (115200 baud)

### Pin Connections

| Peripheral | Pin | Function |
|------------|-----|----------|
| USART2     | PA2 | TX       |
| USART2     | PA3 | RX       |
| I2C1       | PB8 | SCL      |
| I2C1       | PB9 | SDA      |

### I2C LCD Address
- Default address: `0x27` (can be configured in `lcd_i2c_driver.h`)
- Alternative address: `0x3F` (for some LCD modules)

## Software Requirements

### Development Tools
- **IDE**: STM32CubeIDE, CLion, or Visual Studio Code
- **Build System**: CMake 3.22 or higher
- **Toolchain**: ARM GCC toolchain
- **Debugger**: OpenOCD or ST-Link GDB server

### Dependencies
- STM32CubeMX HAL Library for STM32F0
- Standard C library (C11 or higher)

## Project Structure

```
dma_uart_driver/
├── Core/
│   ├── Inc/
│   │   ├── main.h
│   │   ├── uart_dma_driver.h      # UART DMA driver header
│   │   ├── lcd_i2c_driver.h       # LCD I2C driver header
│   │   └── stm32f0xx_hal_conf.h
│   └── Src/
│       ├── main.c                  # Main application
│       ├── uart_dma_driver.c       # UART DMA implementation
│       ├── lcd_i2c_driver.c        # LCD I2C implementation
│       └── stm32f0xx_hal_msp.c
├── Drivers/                        # STM32 HAL drivers
├── CMakeLists.txt                  # CMake build configuration
├── STM32F091XX_FLASH.ld           # Linker script
└── stm32f091rc_uart_dma_driver.ioc # STM32CubeMX project
```

## Building the Project

### Using CMake

1. **Clone the repository**:
```bash
git clone https://github.com/Matthew-Oduamafu/dma_uart_driver.git
cd dma_uart_driver
```

2. **Configure the build**:
```bash
mkdir build
cd build
cmake ..
```

3. **Build the project**:
```bash
cmake --build .
```

4. **Flash to device**:
```bash
# Using OpenOCD
openocd -f interface/stlink.cfg -f target/stm32f0x.cfg -c "program stm32f091rc_uart_dma_driver.elf verify reset exit"

# Or using ST-Link utility
st-flash write stm32f091rc_uart_dma_driver.bin 0x8000000
```

### Using STM32CubeIDE

1. Import the project: `File` → `Import` → `Existing Projects into Workspace`
2. Select the project directory
3. Build the project: `Project` → `Build Project`
4. Flash and run: `Run` → `Debug` or `Run`

## Usage

### Basic UART DMA Usage

```c
#include "uart_dma_driver.h"

// Declare handles
UART_HandleTypeDef huart2;
DMA_HandleTypeDef hdma_usart2_tx;
UART_DMA_Handle uart_dma;

// Initialize
UART_DMA_Init(&uart_dma, &huart2, &hdma_usart2_tx, NULL);

// Send simple string
UART_DMA_TransmitString(&uart_dma, "Hello, World!\r\n");

// Send formatted data
UART_DMA_Printf(&uart_dma, "Temperature: %.2f°C\r\n", 25.5);

// Logging functions
UART_LogInfo(&uart_dma, "System initialized");
UART_LogWarning(&uart_dma, "Low battery");
UART_LogError(&uart_dma, "Sensor failure");
UART_LogData(&uart_dma, "Voltage", 3.3);
```

### LCD I2C Usage

```c
#include "lcd_i2c_driver.h"

// Declare handles
I2C_HandleTypeDef hi2c1;
LCD_Handle lcd;

// Initialize
LCD_Init(&lcd, &hi2c1);

// Clear and display text
LCD_Clear(&lcd);
LCD_PrintAt(&lcd, 0, 0, "STM32F0 LCD Demo");
LCD_PrintAt(&lcd, 1, 0, "Temperature: 25.5C");

// Custom formatting
LCD_DrawSeparator(&lcd, 2);
LCD_DrawProgressBar(&lcd, 3, 0, 20, 75);  // 75% progress

// Control backlight
LCD_Backlight(&lcd, true);
```

### DMA TX Complete Callback

In your `stm32f0xx_it.c` or main application:

```c
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == USART2) {
        UART_DMA_TxCompleteCallback(&uart_dma);
    }
}
```

## API Reference

### UART DMA Driver Functions

| Function | Description |
|----------|-------------|
| `UART_DMA_Init()` | Initialize UART with DMA handles |
| `UART_DMA_Transmit()` | Transmit raw data buffer |
| `UART_DMA_TransmitString()` | Transmit null-terminated string |
| `UART_DMA_Printf()` | Formatted output (printf-style) |
| `UART_DMA_IsTxBusy()` | Check if transmission is in progress |
| `UART_LogInfo()` | Log info message with [INFO] prefix |
| `UART_LogWarning()` | Log warning with [WARN] prefix |
| `UART_LogError()` | Log error with [ERROR] prefix |
| `UART_LogData()` | Log sensor data with tag and value |

### LCD I2C Driver Functions

| Function | Description |
|----------|-------------|
| `LCD_Init()` | Initialize LCD with I2C handle |
| `LCD_Clear()` | Clear entire display |
| `LCD_SetCursor()` | Position cursor at row, column |
| `LCD_Print()` | Print string at current position |
| `LCD_PrintAt()` | Print string at specific location |
| `LCD_Printf()` | Formatted print at location |
| `LCD_DrawSeparator()` | Draw horizontal separator line |
| `LCD_DrawProgressBar()` | Draw progress bar with percentage |
| `LCD_Backlight()` | Control backlight on/off |

## Configuration

### Buffer Sizes

Edit in `uart_dma_driver.h`:

```c
#define UART_TX_BUFFER_SIZE   512  // TX buffer size in bytes
#define UART_RX_BUFFER_SIZE   128  // RX buffer size in bytes
```

### LCD I2C Address

Edit in `lcd_i2c_driver.h`:

```c
#define LCD_I2C_ADDR  0x27U << 1  // Default address
// #define LCD_I2C_ADDR  0x3FU << 1  // Alternative address
```

### UART Baud Rate

Edit in STM32CubeMX or directly in initialization:

```c
huart2.Init.BaudRate = 115200;  // Standard baud rate
```

## Demo Application

The included demo application cycles through five different modes:

1. **Info Message**: Simple system status logging
2. **Warning Message**: Warning condition demonstration
3. **Error Message**: Error logging example
4. **Sensor Data**: Simulated temperature and humidity readings
5. **Formatted Output**: Structured data with timestamp and counters

All output is displayed on both:
- **UART**: Serial terminal at 115200 baud
- **LCD**: Real-time status on 20x4 display

## Serial Terminal Output Example

```
========================================
  STM32F091RC UART DMA Test
  Baud Rate: 115200
  Date: November 7, 2025
========================================

[INFO] System operational
[WARN] Simulated warning condition
[ERROR] Simulated error for testing
[DATA] Temperature: 20.50
[DATA] Humidity: 50.00
[00005] Msg Count: 5 | Uptime: 10 sec | Free RAM: OK
```

## Troubleshooting

### LCD Not Displaying
- Check I2C address (try 0x27 or 0x3F)
- Verify I2C connections (SDA, SCL)
- Check backpack contrast potentiometer
- Verify 5V power to LCD module

### UART No Output
- Check baud rate matches terminal (115200)
- Verify TX pin connection (PA2)
- Ensure DMA is enabled in CubeMX
- Check UART callback is registered

### DMA Not Working
- Verify DMA channel configuration
- Check NVIC interrupt priorities
- Ensure HAL_UART_TxCpltCallback is called
- Review clock configuration

## Memory Usage

- **Flash**: ~40KB (including HAL drivers)
- **RAM**: ~2KB (including buffers)
- **Stack**: 1KB minimum recommended
- **Heap**: Not required (uses static allocation)

## Performance

- **UART Transfer**: Non-blocking, uses DMA for efficiency
- **CPU Usage**: Minimal during transmission (<1%)
- **Latency**: ~1ms for typical messages
- **Throughput**: Up to 115200 bps (14.4 KB/s)

## Contributing

Contributions are welcome! Please follow these guidelines:

1. Fork the repository
2. Create a feature branch
3. Make your changes with clear commit messages
4. Test thoroughly on hardware
5. Submit a pull request

## License

This project is open source and available under the MIT License.

## Author

**Matthew Oduamafu**

- Created: November 2025
- Contact: [GitHub Profile](https://github.com/Matthew-Oduamafu)

## Acknowledgments

- STMicroelectronics for STM32CubeMX and HAL libraries
- Community contributors and testers

## Version History

- **v1.0.0** (Nov 2025): Initial release
  - UART DMA driver implementation
  - LCD I2C driver with animations
  - Demo application with logging examples

## Future Enhancements

- [ ] UART RX with DMA support
- [ ] Ring buffer implementation
- [ ] Error recovery mechanisms
- [ ] Low-power modes support
- [ ] Additional LCD animations
- [ ] Configuration file support

---

**Note**: This driver is designed for STM32F0 series. For other STM32 families, adjust the HAL includes and peripheral configurations accordingly.
