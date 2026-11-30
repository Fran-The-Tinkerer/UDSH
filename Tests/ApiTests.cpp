#include <cassert>

#include <UDSH/UDSH.hpp>

int main()
{
    UDSH::Initialize();
    UDSH::Shutdown();

    return 0;
}