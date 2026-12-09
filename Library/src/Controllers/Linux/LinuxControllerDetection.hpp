#pragma once
#include <vector>
#include "../ControllerInfo.hpp"
namespace UDSH::Controller::Linux{
std::vector<ControllerInfo> EnumerateHIDDevices();
}
