#include <UDSH/UDSH.hpp>
#include <iostream>
#include "../Controllers/ControllerInfo.hpp"
#ifdef __linux__
#include "../Controllers/Linux/LinuxControllerDetection.hpp"
#endif

namespace UDSH {
    void Initialize(){
        #ifdef __linux__
        const auto controllers {UDSH::Controller::Linux::EnumerateHIDDevices()};
        std::cout << controllers.size() << '\n';
        for (const auto& controller : controllers){
            std::cout << controller.vendorId << '\n';
            std::cout << controller.productId << '\n';
            std::cout << controller.devicePath << '\n';
            std::cout << controller.uniqueId << '\n';
            switch(controller.model){
                case Controller::ControllerModel::DualSense :
                std::cout << "DualSense\n" ;
                break;
                case Controller::ControllerModel::DualSenseEdge :
                std::cout << "DualSense Edge\n" ;
                break;
                case Controller::ControllerModel::Unknown :
                std::cout << "Unknown\n" ;
                break;
            };
            switch(controller.transport){
                case Controller::ControllerTransport::USB :
                std::cout << "USB\n" ;
                break;
                case Controller::ControllerTransport::Bluetooth :
                std::cout << "BT\n" ;
                break;
                case Controller::ControllerTransport::Unknown :
                std::cout << "???\n" ;
                break;
            };
        }
        #endif
    }
    void Shutdown(){

    }



}