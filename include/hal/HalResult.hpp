#pragma once

#include <string>

namespace wms::hal {

enum class HalStatus : std::uint8_t { Ok, Error, Busy, Fault };

struct HalResult {
    HalStatus status{HalStatus::Ok};
    std::string message;

    static HalResult ok() { return {HalStatus::Ok, ""}; }
    static HalResult error(std::string msg) { return {HalStatus::Error, std::move(msg)}; }
    static HalResult fault(std::string msg) { return {HalStatus::Fault, std::move(msg)}; }

    bool success() const { return status == HalStatus::Ok; }
};

}  // namespace wms::hal
