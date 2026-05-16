#include <QApplication>
#include "MainWindow.hpp"
#include <iostream>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    std::cout << "Hello World" << std::endl;
    return app.exec();
}
