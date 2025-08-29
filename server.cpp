
#include "server.h"
#include "connection.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

Server::Server(QObject *parent) : QTcpServer(parent) {}

bool Server::start(quint16 port) {
    if (!initDatabase()) return false;
    if (!listen(QHostAddress::Any, port)) return false;
    return true;
}

bool Server::initDatabase() {
    db_ = QSqlDatabase::addDatabase("QSQLITE");
    db_.setDatabaseName("users.db");
    if (!db_.open()) {
        qCritical() << "DB open failed:" << db_.lastError().text();
        return false;
    }
    QSqlQuery q;
    const char *ddl =
        "CREATE TABLE IF NOT EXISTS users ("
        " id INTEGER PRIMARY KEY AUTOINCREMENT,"
        " username TEXT UNIQUE NOT NULL,"
        " password TEXT NOT NULL"
        ")";
    if (!q.exec(ddl)) {
        qCritical() << "Create table failed:" << q.lastError().text();
        return false;
    }
    return true;
}

void Server::incomingConnection(qintptr socketDescriptor) {
    auto *conn = new Connection(socketDescriptor, this);
    connect(conn, &Connection::finished, conn, &QObject::deleteLater);
}
