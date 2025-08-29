
#include "connection.h"
#include <QJsonDocument>
#include <QSqlQuery>
#include <QSqlError>
#include <QCryptographicHash>
#include <QDebug>

Connection::Connection(qintptr socketDescriptor, QObject *parent)
    : QObject(parent), sock_(new QTcpSocket(this)) {

    sock_->setSocketDescriptor(socketDescriptor);
    connect(sock_, &QTcpSocket::readyRead, this, &Connection::onReadyRead);
    connect(sock_, &QTcpSocket::disconnected, this, &Connection::onDisconnected);
}

void Connection::onReadyRead() {
    buffer_.append(sock_->readAll());
    // 按 '\n' 分帧
    int idx;
    while ((idx = buffer_.indexOf('\n')) != -1) {
        QByteArray line = buffer_.left(idx);
        buffer_.remove(0, idx + 1);
        if (line.trimmed().isEmpty()) continue;

        QJsonParseError err{};
        auto doc = QJsonDocument::fromJson(line, &err);
        if (err.error != QJsonParseError::NoError || !doc.isObject()) {
            sendJson({{"status", "error"}, {"message", "invalid json"}});
            continue;
        }
        handleJson(doc.object());
    }
}

void Connection::onDisconnected() {
    sock_->deleteLater();
    emit finished();
}

void Connection::handleJson(const QJsonObject &obj) {
    const QString action = obj.value("action").toString();
    const QString u = obj.value("username").toString().trimmed();
    const QString p = obj.value("password").toString();

    if (u.isEmpty() || p.isEmpty()) {
        sendJson({{"status","error"},{"message","username/password required"}});
        return;
    }

    if (action == "register") {
        if (userExists(u)) {
            sendJson({{"status","fail"},{"message","user exists"}});
            return;
        }
        if (addUser(u, p)) {
            sendJson({{"status","ok"},{"message","registered"}});
        } else {
            sendJson({{"status","error"},{"message","db insert failed"}});
        }
    } else if (action == "login") {
        if (checkUser(u, p)) {
            sendJson({{"status","ok"},{"message","login success"}});
        } else {
            sendJson({{"status","fail"},{"message","invalid credentials"}});
        }
    } else {
        sendJson({{"status","error"},{"message","unknown action"}});
    }
}

void Connection::sendJson(const QJsonObject &obj) {
    QJsonDocument doc(obj);
    QByteArray out = doc.toJson(QJsonDocument::Compact);
    out.append('\n');
    sock_->write(out);
    sock_->flush();
}

QString Connection::hashPassword(const QString &pwd) {
    return QString(QCryptographicHash::hash(pwd.toUtf8(), QCryptographicHash::Sha256).toHex());
}

bool Connection::userExists(const QString &u) {
    QSqlQuery q;
    q.prepare("SELECT 1 FROM users WHERE username=:u");
    q.bindValue(":u", u);
    if (!q.exec()) return false;
    return q.next();
}

bool Connection::addUser(const QString &u, const QString &pwd) {
    QSqlQuery q;
    q.prepare("INSERT INTO users(username,password) VALUES(:u,:p)");
    q.bindValue(":u", u);
    q.bindValue(":p", hashPassword(pwd));
    return q.exec();
}

bool Connection::checkUser(const QString &u, const QString &pwd) {
    QSqlQuery q;
    q.prepare("SELECT password FROM users WHERE username=:u");
    q.bindValue(":u", u);
    if (!q.exec()) return false;
    if (!q.next()) return false;
    return q.value(0).toString() == hashPassword(pwd);
}
