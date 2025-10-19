#ifndef MOTORCONTROLLER_H
#define MOTORCONTROLLER_H

#include "GPIO.h"

class MotorController {
public:
    MotorController(int in1, int in2, int ena);
    ~MotorController();
    
    bool initialize();
    void forward(int speed = 100);
    void backward(int speed = 100);
    void stop();
    void setSpeed(int speed);
    
private:
    int IN1, IN2, ENA;
    GPIO gpio;
    int currentSpeed;
    
    bool setupPin(int pin, const std::string& direction);
};

#endif