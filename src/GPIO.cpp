#include "GPIO.h"
#include <fstream>
#include <iostream>
#include <system_error>

GPIO::GPIO() {}

GPIO::~GPIO() {}

bool GPIO::exportGPIO(int pin) {
    return writeToFile("/sys/class/gpio/export", std::to_string(pin));
}

bool GPIO::unexportGPIO(int pin) {
    return writeToFile("/sys/class/gpio/unexport", std::to_string(pin));
}

bool GPIO::setDirection(int pin, const std::string& direction) {
    std::string path = "/sys/class/gpio/gpio" + std::to_string(pin) + "/direction";
    return writeToFile(path, direction);
}

bool GPIO::setValue(int pin, int value) {
    std::string path = "/sys/class/gpio/gpio" + std::to_string(pin) + "/value";
    return writeToFile(path, std::to_string(value));
}

int GPIO::getValue(int pin) {
    std::string value = readFromFile("/sys/class/gpio/gpio" + std::to_string(pin) + "/value");
    return std::stoi(value);
}

bool GPIO::writeToFile(const std::string& path, const std::string& value) {
    std::ofstream file(path);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << path << std::endl;
        return false;
    }
    file << value;
    file.close();
    return true;
}

std::string GPIO::readFromFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << path << std::endl;
        return "";
    }
    std::string value;
    file >> value;
    file.close();
    return value;
}