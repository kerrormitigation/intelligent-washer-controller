# Industrial Washing Machine System

Production-style embedded control software for an industrial washing machine, implemented in **Modern C++17** with layered architecture, SOLID design, multithreading, and simulated hardware drivers.

## Architecture

```
┌─────────────────────────────────────────────────────────────┐
│  app/          WashingMachineController (facade)            │
├─────────────────────────────────────────────────────────────┤
│  services/     Scheduler, EventManager, Watchdog,           │
│                Diagnostics, ConfigManager                   │
├─────────────────────────────────────────────────────────────┤
│  core/         State Machine, States, FaultDetector         │
├─────────────────────────────────────────────────────────────┤
│  hal/          Motor, Water, Heater, Sensor HAL             │
├─────────────────────────────────────────────────────────────┤
│  drivers/      Simulated embedded drivers                   │
├─────────────────────────────────────────────────────────────┤
│  utils/        Thread-safe Logger, Queue, Types             │
└─────────────────────────────────────────────────────────────┘
```

## Features

| Feature | Implementation |
|---------|----------------|
| State machine | `core::StateMachine` + 11 operational states |
| Water fill/drain | `SimulatedWaterDriver` + `WaterHal` |
| Motor / spin | `SimulatedMotorDriver` + `MotorHal` |
| Heater | `SimulatedHeaterDriver` + `HeaterHal` |
| Sensors | `SimulatedSensorDriver` + `SensorHal` |
| Fault detection | `core::FaultDetector` |
| Scheduler | `services::Scheduler` (dedicated thread) |
| Event manager | `services::EventManager` (pub/sub queue) |
| Watchdog | `services::Watchdog` |
| Diagnostics | `services::Diagnostics` |
| Configuration | `services::ConfigManager` |
| Logging | Thread-safe `utils::Logger` singleton |

## Wash Cycle States

```
Idle → DoorCheck → Filling → Heating → Washing → Rinsing
     → Draining → Spinning → Complete → Idle

Branches: Paused, Fault (from any active state)
```

## Project Structure

```
washing-machine-system/
├── CMakeLists.txt
├── README.md
├── include/
│   ├── app/
│   ├── core/
│   ├── drivers/
│   ├── hal/
│   ├── services/
│   └── utils/
├── src/
│   ├── app/
│   ├── core/
│   ├── drivers/
│   ├── hal/
│   ├── services/
│   ├── utils/
│   └── main.cpp
└── tests/
```

## Build Requirements

- CMake 3.16+
- C++17 compiler (MSVC 2019+, GCC 9+, Clang 10+)

## Build & Run

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

### Run application

```bash
./washing_machine_app    # Linux/macOS
washing_machine_app.exe  # Windows
```

### Run tests

```bash
ctest --test-dir build
# or
./build/wms_tests
```

## Interactive Commands

| Command | Description |
|---------|-------------|
| `demo` | Run full automated wash cycle |
| `start [quick\|normal\|heavy\|delicate]` | Start cycle |
| `pause` / `resume` / `stop` | Cycle control |
| `status` | Print diagnostics snapshot |
| `clear` | Clear fault and return to Idle |
| `quit` | Shutdown |

## Design Principles

- **SOLID**: Interface segregation on HAL/drivers; dependency injection via `HalFactory`
- **State pattern**: Each wash phase is an `IState` implementation
- **Fault tolerance**: Safe actuator shutdown, fault state, watchdog timeout
- **Thread safety**: Mutex-protected logger, event queue, diagnostics, state machine
- **HAL abstraction**: Application logic never touches driver implementations directly

## Configuration Keys

| Key | Default | Description |
|-----|---------|-------------|
| `tick_interval_ms` | 100 | Control loop period |
| `watchdog_timeout_ms` | 5000 | Watchdog limit |
| `default_cycle` | Normal | Default program |
| `log_level` | Info | Minimum log level |

## License

MIT — use freely for education and prototyping.
