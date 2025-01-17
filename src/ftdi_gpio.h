#ifndef FTDI_GPIO_H
#define FTDI_GPIO_H

#include <iostream>
#include <stdexcept>
#include <iomanip>
#include <libftdi1/ftdi.h>

class FTDIGPIO {
public:
    // Constructor: Initializes the FTDI device
    FTDIGPIO(const unsigned long deviceID);

    // Destructor: Cleans up resources and closes the FTDI device
    ~FTDIGPIO();

    // Configure GPIO pins for boot and reset
    void configurePins();

    // Set the boot pin state (true = high, false = low)
    void setBootPin(bool state);

    // Set the reset pin state (true = high, false = low)
    void setResetPin(bool state);

private:
    struct ftdi_context *ftdi; // Handle to the FTDI device

    // Command buffers for setting pin states
    uint8_t gpioCommand;

    void writeGPIO();

    // Constants for pin bit masks
    static constexpr uint8_t BOOT_PIN_MASK = 0x10; // ADBUS4
    static constexpr uint8_t RESET_PIN_MASK = 0x20; // ADBUS5
};

#endif // FTDI_GPIO_H
