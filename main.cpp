#include <QCoreApplication>


#include "server.h"
#include <QCoreApplication>
#include <QDebug>

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    Server s;
    if (!s.start(5555)) { // 监听 5555 端口
        qCritical() << "Server failed to start";
        return 1;
    }
    qInfo() << "Server started on port 5555";
    return app.exec();
}
