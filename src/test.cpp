#include <iostream>
#include <chrono>
#include <thread>
#include <vector>
#include <iomanip>
#include <functional>

#include "GPIO.h"
#include "MotorController.h"
#include "UltrasonicSensor.h"

class HardwareTester {
private:
    GPIO gpio;
    MotorController leftMotor;
    MotorController rightMotor;
    UltrasonicSensor frontSensor;
    UltrasonicSensor rearSensor;
    
    
    std::vector<int> testPins = {17, 18, 27, 22, 23, 24, 5, 6, 13, 19};

public:
    HardwareTester() 
        : leftMotor(17, 18, 27),      // Left motor pins
          rightMotor(22, 23, 24),     // Right motor pins
          frontSensor(5, 6),          // Front sensor pins
          rearSensor(13, 19) {        // Rear sensor pins
    }

    void runAllTests() {
        std::cout << "==============================================" << std::endl;
        std::cout << "    ADAS HARDWARE COMPREHENSIVE TEST SUITE    " << std::endl;
        std::cout << "==============================================" << std::endl;
        
        // Test GPIO Pins
        testGPIOPins();
        
        // Test Motors
        testMotors();
        
        // Test Ultrasonic Sensors
        testUltrasonicSensors();
        
        // Test Integrated System
        testIntegratedSystem();
        
        std::cout << "==============================================" << std::endl;
        std::cout << "           ALL TESTS COMPLETED               " << std::endl;
        std::cout << "==============================================" << std::endl;
    }

    void testGPIOPins() {
        std::cout << "\n[1] TESTING GPIO PINS" << std::endl;
        std::cout << "---------------------" << std::endl;
        
        int passed = 0;
        int failed = 0;
        
        for (int pin : testPins) {
            std::cout << "Testing GPIO " << pin << "... ";
            
            // Export pin
            if (!gpio.exportGPIO(pin)) {
                std::cout << "FAILED (Export)" << std::endl;
                failed++;
                continue;
            }
            
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            
            // Set as output
            if (!gpio.setDirection(pin, "out")) {
                std::cout << "FAILED (Direction Set)" << std::endl;
                failed++;
                continue;
            }
            
            // Test high
            if (!gpio.setValue(pin, 1)) {
                std::cout << "FAILED (Set High)" << std::endl;
                failed++;
                continue;
            }
            
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            
            // Test low
            if (!gpio.setValue(pin, 0)) {
                std::cout << "FAILED (Set Low)" << std::endl;
                failed++;
                continue;
            }
            
            // Unexport
            if (!gpio.unexportGPIO(pin)) {
                std::cout << "FAILED (Unexport)" << std::endl;
                failed++;
                continue;
            }
            
            std::cout << "PASSED" << std::endl;
            passed++;
        }
        
        std::cout << "GPIO Test Results: " << passed << " passed, " << failed << " failed" << std::endl;
    }

    void testMotors() {
        std::cout << "\n[2] TESTING MOTORS" << std::endl;
        std::cout << "------------------" << std::endl;
        
        // Initialize motors
        std::cout << "Initializing motors... ";
        if (!leftMotor.initialize() || !rightMotor.initialize()) {
            std::cout << "FAILED" << std::endl;
            return;
        }
        std::cout << "SUCCESS" << std::endl;
        
        // Test sequences - using lambda functions directly
        std::cout << "Testing: Left Motor Forward... ";
        std::cout.flush();
        leftMotor.forward(80);
        std::cout << "RUNNING (3 seconds)" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(3));
        leftMotor.stop();
        std::cout << "Completed: Left Motor Forward" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        
        std::cout << "Testing: Left Motor Backward... ";
        std::cout.flush();
        leftMotor.backward(80);
        std::cout << "RUNNING (3 seconds)" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(3));
        leftMotor.stop();
        std::cout << "Completed: Left Motor Backward" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        
        std::cout << "Testing: Right Motor Forward... ";
        std::cout.flush();
        rightMotor.forward(80);
        std::cout << "RUNNING (3 seconds)" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(3));
        rightMotor.stop();
        std::cout << "Completed: Right Motor Forward" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        
        std::cout << "Testing: Right Motor Backward... ";
        std::cout.flush();
        rightMotor.backward(80);
        std::cout << "RUNNING (3 seconds)" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(3));
        rightMotor.stop();
        std::cout << "Completed: Right Motor Backward" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        
        std::cout << "Testing: Both Motors Forward... ";
        std::cout.flush();
        leftMotor.forward(80);
        rightMotor.forward(80);
        std::cout << "RUNNING (3 seconds)" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(3));
        leftMotor.stop();
        rightMotor.stop();
        std::cout << "Completed: Both Motors Forward" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        
        std::cout << "Testing: Both Motors Backward... ";
        std::cout.flush();
        leftMotor.backward(80);
        rightMotor.backward(80);
        std::cout << "RUNNING (3 seconds)" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(3));
        leftMotor.stop();
        rightMotor.stop();
        std::cout << "Completed: Both Motors Backward" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        
        std::cout << "Testing: Differential Steering (Left)... ";
        std::cout.flush();
        leftMotor.forward(40);
        rightMotor.forward(80);
        std::cout << "RUNNING (3 seconds)" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(3));
        leftMotor.stop();
        rightMotor.stop();
        std::cout << "Completed: Differential Steering (Left)" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        
        std::cout << "Testing: Differential Steering (Right)... ";
        std::cout.flush();
        leftMotor.forward(80);
        rightMotor.forward(40);
        std::cout << "RUNNING (3 seconds)" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(3));
        leftMotor.stop();
        rightMotor.stop();
        std::cout << "Completed: Differential Steering (Right)" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        
        std::cout << "Motor testing completed!" << std::endl;
    }

    void testUltrasonicSensors() {
        std::cout << "\n[3] TESTING ULTRASONIC SENSORS" << std::endl;
        std::cout << "------------------------------" << std::endl;
        
        // Initialize sensors
        std::cout << "Initializing sensors... ";
        if (!frontSensor.initialize() || !rearSensor.initialize()) {
            std::cout << "FAILED" << std::endl;
            return;
        }
        std::cout << "SUCCESS" << std::endl;
        
        std::cout << "\nTaking 10 distance measurements from each sensor:" << std::endl;
        std::cout << std::setw(5) << "Reading" << std::setw(10) << "Front(cm)" 
                  << std::setw(10) << "Rear(cm)" << std::setw(15) << "Status" << std::endl;
        std::cout << std::string(40, '-') << std::endl;
        
        int frontValid = 0, rearValid = 0;
        
        for (int i = 1; i <= 10; i++) {
            double frontDist = frontSensor.getDistanceCM();
            double rearDist = rearSensor.getDistanceCM();
            
            std::string frontStatus = (frontDist > 0 && frontDist < 400) ? "VALID" : "INVALID";
            std::string rearStatus = (rearDist > 0 && rearDist < 400) ? "VALID" : "INVALID";
            
            if (frontStatus == "VALID") frontValid++;
            if (rearStatus == "VALID") rearValid++;
            
            std::cout << std::setw(5) << i 
                      << std::setw(10) << std::fixed << std::setprecision(2) << frontDist
                      << std::setw(10) << std::fixed << std::setprecision(2) << rearDist
                      << std::setw(15) << (frontStatus == "VALID" && rearStatus == "VALID" ? "BOTH OK" : "CHECK SENSORS")
                      << std::endl;
            
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
        
        std::cout << "\nSensor Test Summary:" << std::endl;
        std::cout << "Front Sensor: " << frontValid << "/10 valid readings (" << (frontValid * 10) << "%)" << std::endl;
        std::cout << "Rear Sensor:  " << rearValid << "/10 valid readings (" << (rearValid * 10) << "%)" << std::endl;
        
        if (frontValid >= 8 && rearValid >= 8) {
            std::cout << "SENSORS: PASSED" << std::endl;
        } else {
            std::cout << "SENSORS: NEEDS ATTENTION" << std::endl;
        }
    }

    void testIntegratedSystem() {
        std::cout << "\n[4] TESTING INTEGRATED SYSTEM" << std::endl;
        std::cout << "-----------------------------" << std::endl;
        
        std::cout << "Testing collision avoidance system..." << std::endl;
        std::cout << "Place an object within 20cm of front sensor to test automatic stop." << std::endl;
        std::cout << "Press Enter to start test...";
        std::cin.ignore();
        std::cin.get();
        
        // Initialize all components
        leftMotor.initialize();
        rightMotor.initialize();
        frontSensor.initialize();
        rearSensor.initialize();
        
        // Test 1: Normal operation (no obstacle)
        std::cout << "\nTest 1: Normal forward movement (no obstacle)" << std::endl;
        std::cout << "Motors should run for 5 seconds..." << std::endl;
        
        leftMotor.forward(100);
        rightMotor.forward(100);
        
        for (int i = 0; i < 5; i++) {
            double dist = frontSensor.getDistanceCM();
            std::cout << "Distance: " << std::fixed << std::setprecision(2) << dist << " cm" << std::endl;
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        
        leftMotor.stop();
        rightMotor.stop();
        
        std::cout << "Test 1 completed." << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(2));
        

        std::cout << "\nTest 2: Obstacle detection and automatic stop" << std::endl;
        std::cout << "Place an object close to front sensor now!" << std::endl;
        std::cout << "Press Enter to continue...";
        std::cin.ignore();
        std::cin.get();
        
        bool obstacleDetected = false;
        leftMotor.forward(60);
        rightMotor.forward(60);
        
        for (int i = 0; i < 10; i++) {
            double dist = frontSensor.getDistanceCM();
            std::cout << "Distance: " << std::fixed << std::setprecision(2) << dist << " cm";
            
            if (dist > 0 && dist < 20.0) {
                std::cout << " -> OBSTACLE DETECTED! STOPPING MOTORS." << std::endl;
                leftMotor.stop();
                rightMotor.stop();
                obstacleDetected = true;
                break;
            } else {
                std::cout << " -> Clear" << std::endl;
            }
            
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        
        if (!obstacleDetected) {
            leftMotor.stop();
            rightMotor.stop();
            std::cout << "No obstacle detected within timeout." << std::endl;
        }
        
        std::cout << "\nTest 3: Rear sensor monitoring" << std::endl;
        std::cout << "Monitoring rear sensor for 5 seconds..." << std::endl;
        
        for (int i = 0; i < 5; i++) {
            double rearDist = rearSensor.getDistanceCM();
            std::cout << "Rear Distance: " << std::fixed << std::setprecision(2) << rearDist << " cm" << std::endl;
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        
        std::cout << "\nIntegrated System Test Completed!" << std::endl;
        
        // Cleanup
        leftMotor.stop();
        rightMotor.stop();
    }

    // Individual test methods for menu
    void testGPIOPinsOnly() {
        std::cout << "\n[GPIO PINS TEST ONLY]" << std::endl;
        std::cout << "=====================" << std::endl;
        testGPIOPins();
    }
    
    void testMotorsOnly() {
        std::cout << "\n[MOTORS TEST ONLY]" << std::endl;
        std::cout << "==================" << std::endl;
        testMotors();
    }
    
    void testUltrasonicSensorsOnly() {
        std::cout << "\n[ULTRASONIC SENSORS TEST ONLY]" << std::endl;
        std::cout << "==============================" << std::endl;
        testUltrasonicSensors();
    }
    
    void testIntegratedSystemOnly() {
        std::cout << "\n[INTEGRATED SYSTEM TEST ONLY]" << std::endl;
        std::cout << "=============================" << std::endl;
        testIntegratedSystem();
    }
};

void printTestMenu() {
    std::cout << "\nADAS Hardware Test Menu" << std::endl;
    std::cout << "=======================" << std::endl;
    std::cout << "1. Run All Tests" << std::endl;
    std::cout << "2. Test GPIO Pins Only" << std::endl;
    std::cout << "3. Test Motors Only" << std::endl;
    std::cout << "4. Test Ultrasonic Sensors Only" << std::endl;
    std::cout << "5. Test Integrated System Only" << std::endl;
    std::cout << "6. Exit" << std::endl;
    std::cout << "Choose an option (1-6): ";
}

int main() {
    std::cout << "==============================================" << std::endl;
    std::cout << "    ADAS HARDWARE TESTING APPLICATION        " << std::endl;
    std::cout << "    Raspberry Pi 3 + L298N + HC-SR04         " << std::endl;
    std::cout << "==============================================" << std::endl;
    
    HardwareTester tester;
    int choice = 0;
    
    while (choice != 6) {
        printTestMenu();
        std::cin >> choice;
        
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        switch (choice) {
            case 1:
                tester.runAllTests();
                break;
            case 2:
                tester.testGPIOPinsOnly();
                break;
            case 3:
                tester.testMotorsOnly();
                break;
            case 4:
                tester.testUltrasonicSensorsOnly();
                break;
            case 5:
                tester.testIntegratedSystemOnly();
                break;
            case 6:
                std::cout << "Exiting test application. Goodbye!" << std::endl;
                break;
            default:
                std::cout << "Invalid option! Please choose 1-6." << std::endl;
                break;
        }
        
        if (choice != 6) {
            std::cout << "\nPress Enter to continue...";
            std::cin.get();
        }
    }
    
    return 0;
}