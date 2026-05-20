#include "hal/SensorHal.hpp"

namespace wms::hal {

SensorHal::SensorHal(std::shared_ptr<drivers::IAdcDriver> adc, std::shared_ptr<PumpHal> pump,
                     std::shared_ptr<HeaterHal> heater, std::shared_ptr<DoorLockHal> doorLock,
                     std::uint8_t leakAdcChannel)
    : adc_(std::move(adc)),
      pump_(std::move(pump)),
      heater_(std::move(heater)),
      doorLock_(std::move(doorLock)),
      leakChannel_(leakAdcChannel) {}

SensorSnapshot SensorHal::read() const {
    SensorSnapshot s;
    s.waterLevel = pump_->level();
    s.temperature = heater_->temperature();
    s.doorClosed = doorLock_->doorClosed();

    std::uint16_t leakRaw = 0;
    adc_->readChannel(leakChannel_, leakRaw);
    s.leakDetected = leakRaw > 3000;
    s.overflow = s.waterLevel > 48.0f;
    return s;
}

bool SensorHal::safetyOk() const {
    const auto s = read();
    return s.doorClosed && !s.overflow && !s.leakDetected;
}

HalResult SensorHal::selfTest() {
    if (adc_->fault() || pump_->fault() || heater_->fault() || doorLock_->fault()) {
        return HalResult::fault("Sensor self-test failed");
    }
    return HalResult::ok();
}

}  // namespace wms::hal
