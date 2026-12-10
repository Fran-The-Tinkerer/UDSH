#pragma once
#include <cstdint>
#include <string>

namespace UDSH::Controller {

    enum class ControllerModel {

        DualSense,
        DualSenseEdge,
        Unknown
    };
    enum class ControllerTransport {

        USB,
        Bluetooth,
        Unknown
    };

    struct ControllerInfo {
        std::uint16_t vendorId {};
        std::uint16_t productId {};
        ControllerModel model {ControllerModel::Unknown};
        ControllerTransport transport {ControllerTransport::Unknown};
        std::string devicePath {};
        std::string uniqueId {};
    };

}
