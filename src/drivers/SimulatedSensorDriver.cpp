#include "drivers/SimulatedSensorDriver.hpp"

namespace wms::drivers {

SimulatedSensorDriver::SimulatedSensorDriver(std::shared_ptr<IWaterDriver> water,
                                             std::shared_ptr<IHeaterDriver> heater)
    : water_(std::move(water)), heater_(std::move(heater)) {}

SensorReadings SimulatedSensorDriver::read() const {
    std::lock_guard<std::mutex> lock(mutex_);
    SensorReadings readings;
    readings.waterLevel = water_->level();
    readings.temperature = heater_->temperature();
    readings.doorClosed = doorClosed_;
    readings.drumLocked = !doorClosed_;
    readings.overflow = overflow_ || readings.waterLevel > 48.0f;
    readings.leakDetected = leak_;
    return readings;
}

void SimulatedSensorDriver::setDoorClosed(bool closed) {
    std::lock_guard<std::mutex> lock(mutex_);
    doorClosed_ = closed;
}

void SimulatedSensorDriver::injectFault(bool overflow, bool leak) {
    std::lock_guard<std::mutex> lock(mutex_);
    overflow_ = overflow;
    leak_ = leak;
}

}  // namespace wms::drivers
