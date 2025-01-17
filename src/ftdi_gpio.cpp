#include <libftdi1/ftdi.h>
#include <stdexcept>
#include <iostream>
#include "ftdi_gpio.h"

FTDIGPIO::FTDIGPIO(const unsigned long deviceID) {
    ftdi = ftdi_new();
    if (!ftdi) {
        throw std::runtime_error("Failed to initialize FTDI context.");
    }

    int status = ftdi_usb_open(ftdi, 0x0403, 0x6001); // Replace with the appropriate VID/PID
    if (status < 0) {
        std::string errorMsg = "Unable to open FTDI device: " + std::string(ftdi_get_error_string(ftdi));
        ftdi_free(ftdi);
        throw std::runtime_error(errorMsg);
    }

    // Initialize GPIO state
    gpioCommand = 0x00; // All pins low initially
}

FTDIGPIO::~FTDIGPIO() {
    if (ftdi) {
        ftdi_disable_bitbang(ftdi);
        ftdi_usb_close(ftdi);
        ftdi_free(ftdi);
    }
}

void FTDIGPIO::configurePins() {
    // Enable bitbang mode
    int status = ftdi_set_bitmode(ftdi, 0xFF, BITMODE_BITBANG);
    if (status < 0) {
        std::string errorMsg = "Failed to set bitbang mode: " + std::string(ftdi_get_error_string(ftdi));
        ftdi_usb_close(ftdi);
        ftdi_free(ftdi);
        throw std::runtime_error(errorMsg);
    }
}

void FTDIGPIO::setBootPin(bool state) {
    if (state) {
        gpioCommand |= BOOT_PIN_MASK;
    } else {
        gpioCommand &= ~BOOT_PIN_MASK;
    }
    writeGPIO();
}

void FTDIGPIO::setResetPin(bool state) {
    if (state) {
        gpioCommand |= RESET_PIN_MASK;
    } else {
        gpioCommand &= ~RESET_PIN_MASK;
    }
    writeGPIO();
}

void FTDIGPIO::writeGPIO() {
    int status = ftdi_write_data(ftdi, &gpioCommand, 1);
    if (status < 0) {
        throw std::runtime_error("Failed to write GPIO state: " + std::string(ftdi_get_error_string(ftdi)));
    }
}
