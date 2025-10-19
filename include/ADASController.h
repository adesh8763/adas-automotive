#ifndef ADASCONTROLLER_H
#define ADASCONTROLLER_H

#include "MotorController.h"
#include "UltrasonicSensor.h"
#include <atomic>
#include <thread>
#include <mutex>

class ADASController {
public:
    ADASController();
    ~ADASController();
    
    bool initialize();
    void start();
    void stop();
    void emergencyStop();
    
    // ADAS Features
    void collisionAvoidance();
    void adaptiveCruiseControl(double targetDistance = 30.0);
    void laneKeepAssist();  // Simplified version
    
private:
    MotorController leftMotor;
    MotorController rightMotor;
    UltrasonicSensor frontSensor;
    UltrasonicSensor rearSensor;
    
    std::atomic<bool> running;
    std::thread mainThread;
    std::mutex motorMutex;
    
    void mainLoop();
    void setupMotorPins();
    void setupSensorPins();
};

#endif