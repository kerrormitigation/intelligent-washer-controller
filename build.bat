@echo off
setlocal
set SRC=src
set INC=-Iinclude
set CXXFLAGS=-std=c++17 -Wall -Wextra -O2
set OUT=build
if not exist %OUT% mkdir %OUT%

set OBJS=%OUT%\Logger.o %OUT%\Gpio.o %OUT%\Pwm.o %OUT%\Uart.o %OUT%\I2c.o %OUT%\Adc.o ^
%OUT%\MotorHal.o %OUT%\PumpHal.o %OUT%\HeaterHal.o %OUT%\SensorHal.o %OUT%\DoorLockHal.o %OUT%\HalFactory.o ^
%OUT%\StateMachine.o %OUT%\States.o %OUT%\Context.o %OUT%\FaultDetector.o %OUT%\TransitionValidator.o ^
%OUT%\Scheduler.o %OUT%\EventManager.o %OUT%\Watchdog.o %OUT%\Diagnostics.o %OUT%\ConfigManager.o %OUT%\WashOptimizer.o ^
%OUT%\Controller.o %OUT%\ThreadManager.o %OUT%\main.o

g++ %CXXFLAGS% %INC% -c %SRC%\utils\Logger.cpp -o %OUT%\Logger.o
g++ %CXXFLAGS% %INC% -c %SRC%\drivers\SimulatedGpioDriver.cpp -o %OUT%\Gpio.o
g++ %CXXFLAGS% %INC% -c %SRC%\drivers\SimulatedPwmDriver.cpp -o %OUT%\Pwm.o
g++ %CXXFLAGS% %INC% -c %SRC%\drivers\SimulatedUartDriver.cpp -o %OUT%\Uart.o
g++ %CXXFLAGS% %INC% -c %SRC%\drivers\SimulatedI2cDriver.cpp -o %OUT%\I2c.o
g++ %CXXFLAGS% %INC% -c %SRC%\drivers\SimulatedAdcDriver.cpp -o %OUT%\Adc.o
g++ %CXXFLAGS% %INC% -c %SRC%\hal\MotorHal.cpp -o %OUT%\MotorHal.o
g++ %CXXFLAGS% %INC% -c %SRC%\hal\PumpHal.cpp -o %OUT%\PumpHal.o
g++ %CXXFLAGS% %INC% -c %SRC%\hal\HeaterHal.cpp -o %OUT%\HeaterHal.o
g++ %CXXFLAGS% %INC% -c %SRC%\hal\SensorHal.cpp -o %OUT%\SensorHal.o
g++ %CXXFLAGS% %INC% -c %SRC%\hal\DoorLockHal.cpp -o %OUT%\DoorLockHal.o
g++ %CXXFLAGS% %INC% -c %SRC%\hal\HalFactory.cpp -o %OUT%\HalFactory.o
g++ %CXXFLAGS% %INC% -c %SRC%\core\StateMachine.cpp -o %OUT%\StateMachine.o
g++ %CXXFLAGS% %INC% -c %SRC%\core\States.cpp -o %OUT%\States.o
g++ %CXXFLAGS% %INC% -c %SRC%\core\WashingMachineContext.cpp -o %OUT%\Context.o
g++ %CXXFLAGS% %INC% -c %SRC%\core\FaultDetector.cpp -o %OUT%\FaultDetector.o
g++ %CXXFLAGS% %INC% -c %SRC%\core\TransitionValidator.cpp -o %OUT%\TransitionValidator.o
g++ %CXXFLAGS% %INC% -c %SRC%\services\Scheduler.cpp -o %OUT%\Scheduler.o
g++ %CXXFLAGS% %INC% -c %SRC%\services\EventManager.cpp -o %OUT%\EventManager.o
g++ %CXXFLAGS% %INC% -c %SRC%\services\Watchdog.cpp -o %OUT%\Watchdog.o
g++ %CXXFLAGS% %INC% -c %SRC%\services\Diagnostics.cpp -o %OUT%\Diagnostics.o
g++ %CXXFLAGS% %INC% -c %SRC%\services\ConfigManager.cpp -o %OUT%\ConfigManager.o
g++ %CXXFLAGS% %INC% -c %SRC%\services\WashOptimizer.cpp -o %OUT%\WashOptimizer.o
g++ %CXXFLAGS% %INC% -c %SRC%\app\WashingMachineController.cpp -o %OUT%\Controller.o
g++ %CXXFLAGS% %INC% -c %SRC%\app\ThreadManager.cpp -o %OUT%\ThreadManager.o
g++ %CXXFLAGS% %INC% -c %SRC%\main.cpp -o %OUT%\main.o

g++ %CXXFLAGS% %OBJS% -o %OUT%\washing_machine_app.exe -pthread
if %ERRORLEVEL% EQU 0 (
    echo Build OK: %OUT%\washing_machine_app.exe
) else (
    echo Build FAILED
    exit /b 1
)
