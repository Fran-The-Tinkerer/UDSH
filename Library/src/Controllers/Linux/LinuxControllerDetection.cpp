#include <iostream>
#include <string>
#include <filesystem>
#include <fstream>
#include "LinuxControllerDetection.hpp"


namespace UDSH::Controller::Linux{
std::vector<ControllerInfo> EnumerateHIDDevices(){
    std::vector<ControllerInfo> controllers;
    try{
    constexpr unsigned long sonyVID {0x054C};
    constexpr unsigned long dsPID {0x0CE6};
    constexpr unsigned long dsedgePID {0x0DF2};
    constexpr unsigned long usb {0x0003};
    constexpr unsigned long bt {0x0005};

    for (const auto& entry : std::filesystem::directory_iterator("/sys/class/hidraw/")){
        const auto& hid = entry.path() /  "device/uevent";
        std::string uniqueId {};
        unsigned long nbus {};
        unsigned long nVID {};
        unsigned long nPID {};
        std::ifstream device {hid};
        std::string line;
        if(device.is_open()){
            while(std::getline(device, line)){
                if(line.starts_with("HID_UNIQ=")){
                        uniqueId = line.substr(9);
                    }
                if(!(line.starts_with("HID_ID=") && line.size() == 29 && line[11] == ':' && line[20] == ':'))
                    continue;

                    std::string bus {line.substr(7, 4)};
                    std::string vendorID {line.substr(12, 8)};
                    std::string productID {line.substr(21, 8)};
                    if (!(bus.find_first_not_of("0123456789ABCDEFabcdef") == std::string::npos && vendorID.find_first_not_of("0123456789ABCDEFabcdef") == std::string::npos  && productID.find_first_not_of("0123456789ABCDEFabcdef") == std::string::npos ))
                        continue;
                    nbus = std::stoul(bus, nullptr, 16);
                    nVID = std::stoul(vendorID, nullptr, 16);
                    nPID = std::stoul(productID, nullptr, 16);

                }
                if(nVID == sonyVID && (nPID == dsPID || nPID == dsedgePID)){
                        ControllerInfo controller {static_cast<std::uint16_t>(nVID), static_cast<std::uint16_t>(nPID)};
                        std::string hidraw {"/dev/"  + entry.path().filename().string()};

                        if(nPID == dsPID){
                        controller.model = ControllerModel::DualSense;
                        }
                        else if(nPID == dsedgePID){
                            controller.model = ControllerModel::DualSenseEdge;
                        }
                        if(nbus == usb){
                            controller.transport = ControllerTransport::USB;
                        }
                        else if(nbus == bt){
                            controller.transport = ControllerTransport::Bluetooth;
                        }
                        else {
                            controller.transport = ControllerTransport::Unknown;
                        }
                        controller.devicePath = hidraw;
                        controller.uniqueId = uniqueId;
                        controllers.push_back(controller);
                    }
            }
        }
    }
    catch (const std::filesystem::filesystem_error& error){
        std::cerr << error.what() << '\n';
    }
    return controllers;

}

}
