#include "UltrasonicSensor.h"
#include <iostream>
#include <chrono>
#include <thread>

UltrasonicSensor::UltrasonicSensor(int trigger, int echo) 
    : TRIGGER_PIN(trigger), ECHO_PIN(echo) {}

UltrasonicSensor::~UltrasonicSensor() {
    gpio.unexportGPIO(TRIGGER_PIN);
    gpio.unexportGPIO(ECHO_PIN);
}
 
bool UltrasonicSensor::initialize() {
    return setupPins();
}

bool UltrasonicSensor::setupPins() {
    if (!gpio.exportGPIO(TRIGGER_PIN) || !gpio.exportGPIO(ECHO_PIN)) {
        return false;
    }
    
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    
    if (!gpio.setDirection(TRIGGER_PIN, "out") || 
        !gpio.setDirection(ECHO_PIN, "in")) {
        return false;
    }
    
    gpio.setValue(TRIGGER_PIN, 0);
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    
    return true;
}

double UltrasonicSensor::getDistance() {
    return getDistanceCM();
}

double UltrasonicSensor::getDistanceCM() {
    triggerPulse();
    long duration = measurePulseDuration();
    
    if (duration == -1) {
        return -1.0; 
    }
    
    double distance = (duration * 0.000001 * 34300) / 2.0;
    return distance;
}

double UltrasonicSensor::getDistanceIN() {
    double cm = getDistanceCM();
    return cm / 2.54;
}

void UltrasonicSensor::triggerPulse() {
    gpio.setValue(TRIGGER_PIN, 0);
    std::this_thread::sleep_for(std::chrono::microseconds(2));
    
    gpio.setValue(TRIGGER_PIN, 1);
    std::this_thread::sleep_for(std::chrono::microseconds(10));
    
    gpio.setValue(TRIGGER_PIN, 0);
}

long UltrasonicSensor::measurePulseDuration() {
    auto start = std::chrono::high_resolution_clock::now();
    auto timeout = start + std::chrono::milliseconds(100);
    
   
    while (gpio.getValue(ECHO_PIN) == 0) {
        if (std::chrono::high_resolution_clock::now() > timeout) {
            return -1;
        }
    }
    
    auto pulseStart = std::chrono::high_resolution_clock::now();
    timeout = pulseStart + std::chrono::milliseconds(100);
    
    while (gpio.getValue(ECHO_PIN) == 1) {
        if (std::chrono::high_resolution_clock::now() > timeout) {
            return -1;
        }
    }
    
    auto pulseEnd = std::chrono::high_resolution_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(
        pulseEnd - pulseStart);
    
    return duration.count();
}
