cmake_minimum_required(VERSION 3.16)
project(WashingMachineSystem VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(WMS_BUILD_TESTS "Build unit tests" ON)

add_library(wms_utils src/utils/Logger.cpp)
target_include_directories(wms_utils PUBLIC include)

add_library(wms_drivers
    src/drivers/SimulatedGpioDriver.cpp
    src/drivers/SimulatedPwmDriver.cpp
    src/drivers/SimulatedUartDriver.cpp
    src/drivers/SimulatedI2cDriver.cpp
    src/drivers/SimulatedAdcDriver.cpp
)
target_include_directories(wms_drivers PUBLIC include)
target_link_libraries(wms_drivers PUBLIC wms_utils)

add_library(wms_hal
    src/hal/MotorHal.cpp
    src/hal/PumpHal.cpp
    src/hal/HeaterHal.cpp
    src/hal/SensorHal.cpp
    src/hal/DoorLockHal.cpp
    src/hal/HalFactory.cpp
)
target_include_directories(wms_hal PUBLIC include)
target_link_libraries(wms_hal PUBLIC wms_drivers wms_utils)

add_library(wms_core
    src/core/StateMachine.cpp
    src/core/States.cpp
    src/core/WashingMachineContext.cpp
    src/core/FaultDetector.cpp
    src/core/TransitionValidator.cpp
)
target_include_directories(wms_core PUBLIC include)
target_link_libraries(wms_core PUBLIC wms_hal wms_utils)

add_library(wms_services
    src/services/Scheduler.cpp
    src/services/EventManager.cpp
    src/services/Watchdog.cpp
    src/services/Diagnostics.cpp
    src/services/ConfigManager.cpp
    src/services/WashOptimizer.cpp
)
target_include_directories(wms_services PUBLIC include)
target_link_libraries(wms_services PUBLIC wms_core wms_utils)

add_library(wms_app
    src/app/WashingMachineController.cpp
    src/app/ThreadManager.cpp
)
target_include_directories(wms_app PUBLIC include)
target_link_libraries(wms_app PUBLIC wms_services wms_core wms_hal wms_utils)

add_executable(washing_machine_app src/main.cpp)
target_link_libraries(washing_machine_app PRIVATE wms_app)
target_compile_definitions(washing_machine_app PRIVATE WMS_VERSION="${PROJECT_VERSION}")

if(WMS_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

install(TARGETS washing_machine_app RUNTIME DESTINATION bin)
