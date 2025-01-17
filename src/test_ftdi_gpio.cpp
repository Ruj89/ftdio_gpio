#include "ftdi_gpio.h"
#include <cassert>
#include <iostream>

/**
 * Test Suite for the FTDIGPIO class
 */

// Mock Device ID for testing purposes
constexpr unsigned long MOCK_DEVICE_ID = 0x04036014;

/**
 * Test 1: Verify Constructor and Destructor
 */
void testConstructorDestructor() {
    try {
        FTDIGPIO gpio(MOCK_DEVICE_ID);
        std::cout << "[PASS] Constructor and Destructor Test" << std::endl;
    } catch (const std::exception& ex) {
        std::cerr << "[FAIL] Constructor and Destructor Test: " << ex.what() << std::endl;
        assert(false);
    }
}

/**
 * Test 2: Verify GPIO Pin Configuration
 */
void testConfigurePins() {
    try {
        FTDIGPIO gpio(MOCK_DEVICE_ID);
        gpio.configurePins();
        std::cout << "[PASS] Configure Pins Test" << std::endl;
    } catch (const std::exception& ex) {
        std::cerr << "[FAIL] Configure Pins Test: " << ex.what() << std::endl;
        assert(false);
    }
}

/**
 * Test 3: Verify Setting Boot Pin
 */
void testSetBootPin() {
    try {
        FTDIGPIO gpio(MOCK_DEVICE_ID);
        gpio.configurePins();

        // Test setting boot pin high
        gpio.setBootPin(true);
        std::cout << "[PASS] Set Boot Pin High Test" << std::endl;

        // Test setting boot pin low
        gpio.setBootPin(false);
        std::cout << "[PASS] Set Boot Pin Low Test" << std::endl;
    } catch (const std::exception& ex) {
        std::cerr << "[FAIL] Set Boot Pin Test: " << ex.what() << std::endl;
        assert(false);
    }
}

/**
 * Test 4: Verify Setting Reset Pin
 */
void testSetResetPin() {
    try {
        FTDIGPIO gpio(MOCK_DEVICE_ID);
        gpio.configurePins();

        // Test setting reset pin high
        gpio.setResetPin(true);
        std::cout << "[PASS] Set Reset Pin High Test" << std::endl;

        // Test setting reset pin low
        gpio.setResetPin(false);
        std::cout << "[PASS] Set Reset Pin Low Test" << std::endl;
    } catch (const std::exception& ex) {
        std::cerr << "[FAIL] Set Reset Pin Test: " << ex.what() << std::endl;
        assert(false);
    }
}

/**
 * Main function to run all tests
 */
int main() {
    std::cout << "Running FTDIGPIO Tests..." << std::endl;

    // Run tests
    testConstructorDestructor();
    testConfigurePins();
    testSetBootPin();
    testSetResetPin();

    std::cout << "All tests completed." << std::endl;
    return 0;
}
