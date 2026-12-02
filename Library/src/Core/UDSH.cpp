#include <UDSH/UDSH.hpp>
#ifdef __linux__ 
#include "../Controllers/Linux/LinuxControllerDetection.hpp"
#endif

namespace UDSH {
    void Initialize(){
        #ifdef __linux__
        UDSH::Controller::Linux::EnumerateHIDDevices();
        #endif
    }
    void Shutdown(){

    }
    
}
