cmake_minimum_required(VERSION 3.10)
project(ADAS_System)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


include_directories(include)


find_package(Threads REQUIRED)


set(MAIN_SOURCES
    src/GPIO.cpp
    src/MotorController.cpp
    src/UltrasonicSensor.cpp
    src/ADASController.cpp
    src/main.cpp
)


set(TEST_SOURCES
    src/GPIO.cpp
    src/MotorController.cpp
    src/UltrasonicSensor.cpp
    src/test.cpp
)

# Create main executable
add_executable(adas_system ${MAIN_SOURCES})
target_link_libraries(adas_system Threads::Threads)


add_executable(adas_test ${TEST_SOURCES})
target_link_libraries(adas_test Threads::Threads)

install(TARGETS adas_system adas_test DESTINATION bin)