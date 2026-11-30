#include <UDSH/UDSH.hpp>
#include <QApplication>
#include <QLabel>

int main(int argc, char *argv[]){

    QApplication app(argc, argv);

    UDSH::Initialize();

    QLabel window("Universal DualSense Haptics");
    window.setWindowTitle("UDSH App");
    window.resize(500, 300);
    window.show();
    const int result = app.exec();
    UDSH::Shutdown();
    return result;
}