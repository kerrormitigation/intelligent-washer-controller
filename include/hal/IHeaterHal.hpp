#pragma once

#include "utils/Types.hpp"

namespace wms::hal {

/// Hardware abstraction for water heating.
class IHeaterHal {
public:
    virtual ~IHeaterHal() = default;

    virtual void heatOn() = 0;
    virtual void heatOff() = 0;
    virtual utils::TemperatureCelsius temperature() const = 0;
    virtual bool fault() const = 0;
};

}  // namespace wms::hal
