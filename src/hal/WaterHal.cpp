#include "hal/WaterHal.hpp"

#include "drivers/SimulatedWaterDriver.hpp"

namespace wms::hal {

WaterHal::WaterHal(std::shared_ptr<drivers::IWaterDriver> driver) : driver_(std::move(driver)) {}

void WaterHal::startFill() {
    driver_->closeDrain();
    driver_->openInlet();
}

void WaterHal::stopFill() {
    driver_->closeInlet();
}

void WaterHal::startDrain() {
    driver_->closeInlet();
    driver_->openDrain();
}

void WaterHal::stopDrain() {
    driver_->closeDrain();
}

utils::WaterLevelLiters WaterHal::level() const {
    return driver_->level();
}

bool WaterHal::fault() const {
    return driver_->inletFault() || driver_->drainFault();
}

void WaterHal::tick(utils::Milliseconds deltaMs) {
    driver_->simulateTick(deltaMs);
}

}  // namespace wms::hal
