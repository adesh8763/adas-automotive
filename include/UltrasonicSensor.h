#ifndef ULTRASONICSENSOR_H
#define ULTRASONICSENSOR_H

#include "GPIO.h"
#include <chrono>
#include <thread>

class UltrasonicSensor {
public:
    UltrasonicSensor(int trigger, int echo);
    ~UltrasonicSensor();
    
    bool initialize();
    double getDistance();
    double getDistanceCM();  
    double getDistanceIN();
    
private:
    int TRIGGER_PIN;
    int ECHO_PIN;
    GPIO gpio;
    
    bool setupPins();
    void triggerPulse();
    long measurePulseDuration();
};

#endif