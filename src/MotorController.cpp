#include "MotorController.h"
#include <iostream>
#include <thread>
#include <chrono>

MotorController::MotorController(int in1, int in2, int ena) 
    : IN1(in1), IN2(in2), ENA(ena), currentSpeed(0) {}

MotorController::~MotorController() {
    stop();
    // Cleanup GPIO pins
    gpio.unexportGPIO(IN1);
    gpio.unexportGPIO(IN2);
    gpio.unexportGPIO(ENA);
}

bool MotorController::initialize() {
    if (!setupPin(IN1, "out") || !setupPin(IN2, "out") || !setupPin(ENA, "out")) {
        return false;
    }
    stop();
    return true;
}

bool MotorController::setupPin(int pin, const std::string& direction) {
    if (!gpio.exportGPIO(pin)) {
        std::cerr << "Failed to export GPIO " << pin << std::endl;
        return false;
    }
    
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    
    if (!gpio.setDirection(pin, direction)) {
        std::cerr << "Failed to set direction for GPIO " << pin << std::endl;
        return false;
    }
    
    return true;
}

void MotorController::forward(int speed) {
    setSpeed(speed);
    gpio.setValue(IN1, 1);
    gpio.setValue(IN2, 0);
}

void MotorController::backward(int speed) {
    setSpeed(speed);
    gpio.setValue(IN1, 0);
    gpio.setValue(IN2, 1);
}

void MotorController::stop() {
    gpio.setValue(IN1, 0);
    gpio.setValue(IN2, 0);
    setSpeed(0);
}

void MotorController::setSpeed(int speed) {
    currentSpeed = speed;
    // For PWM implementation, you would need to use hardware PWM or software PWM
    // This is a simplified version
    gpio.setValue(ENA, speed > 0 ? 1 : 0);
}