#include <iostream>
#include <string>
#include <filesystem>
#include <fstream>
#include "LinuxControllerDetection.hpp"


namespace UDSH::Controller::Linux{
void EnumerateHIDDevices(){
    try{
    constexpr unsigned long sonyVID {0x054C};
    constexpr unsigned long dsPID {0x0CE6};
    constexpr unsigned long dsedgePID {0x0DF2};
    constexpr unsigned long usb {0x0003};
    constexpr unsigned long bt {0x0005};

    for (const auto& entry : std::filesystem::directory_iterator("/sys/class/hidraw/")){
        const auto& hid = entry.path() /  "device/uevent";
        
        std::ifstream device {hid};
        std::string line;
        if(device.is_open()){
            while(std::getline(device, line)){
                if(!(line.starts_with("HID_ID=") && line.size() == 29 && line[11] == ':' && line[20] == ':'))
                    continue;

                    std::string bus {line.substr(7, 4)};
                    std::string vendorID {line.substr(12, 8)};
                    std::string productID {line.substr(21, 8)};
                    if (!(bus.find_first_not_of("0123456789ABCDEFabcdef") == std::string::npos && vendorID.find_first_not_of("0123456789ABCDEFabcdef") == std::string::npos  && productID.find_first_not_of("0123456789ABCDEFabcdef") == std::string::npos ))
                        continue;
                    unsigned long nbus {std::stoul(bus, nullptr, 16)};
                    unsigned long nVID {std::stoul(vendorID, nullptr, 16)};
                    unsigned long nPID {std::stoul(productID, nullptr, 16)};

                    if(nVID == sonyVID && (nPID == dsPID || nPID == dsedgePID)){
                        
                        if(nPID == dsPID){
                        std::cout << "DualSense detected!\n";
                        }
                        else if(nPID == dsedgePID){
                            std::cout << "DualSense Edge detected!\n";
                        }
                        std::cout << "Device: " << entry.path() << '\n';

                        if(nbus == usb){
                            std::cout << "Transport: USB\n";
                        } 
                        else if(nbus == bt){
                            std::cout << "Transport: Bluetooth\n";
                        } 
                        else {
                            std::cout << "Transport: Unknown\n";
                        }
                        std::cout << "VendorID: " << nVID << '\n';
                        std::cout << "ProductID: " << nPID << '\n';
                    }
                }
            }
        }
    }
    catch (const std::filesystem::filesystem_error& error){
        std::cerr << error.what() << '\n';
    }
        
}

}



