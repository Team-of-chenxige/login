

#ifndef CONNECTION_H
#define CONNECTION_H

#include <QTcpSocket>
#include <QJsonObject>

class Connection : public QObject {
    Q_OBJECT
public:
    explicit Connection(qintptr socketDescriptor, QObject *parent = nullptr);

signals:
    void finished();

private slots:
    void onReadyRead();
    void onDisconnected();

private:
    void handleJson(const QJsonObject &obj);
    void sendJson(const QJsonObject &obj);
    QString hashPassword(const QString &pwd);
    bool userExists(const QString &u);
    bool addUser(const QString &u, const QString &pwd);
    bool checkUser(const QString &u, const QString &pwd);

    QTcpSocket *sock_;
    QByteArray buffer_;
};

#endif // CONNECTION_H
