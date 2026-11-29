#include <QCoreApplication>
#include <sodium.h>
#include <iostream>
#include "Server.h"
#include "Board.h"
#include <QDebug>

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);

    if(sodium_init() < 0) {
        std::cerr << "===== FAILED INIT SODIUM =====" << '\n';
        return 1;
    }

    Server server("frutibandas", 8080);

    if(!server.isRunning()) {
        return 1;
    }

    return app.exec();

/*
    Board b;
    auto json = b.toJson();
    qDebug() << json << '\n';
    return 0;
*/
}
