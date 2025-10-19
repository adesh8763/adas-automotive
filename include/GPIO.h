#ifndef GPIO_H
#define GPIO_H

#include <string>

class GPIO {
public:
    GPIO();
    ~GPIO();
    
    bool exportGPIO(int pin);
    bool unexportGPIO(int pin);
    bool setDirection(int pin, const std::string& direction);
    bool setValue(int pin, int value);
    int getValue(int pin);
    
private:
    bool writeToFile(const std::string& path, const std::string& value);
    std::string readFromFile(const std::string& path);
};

#endif