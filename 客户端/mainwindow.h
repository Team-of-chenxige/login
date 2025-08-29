#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTcpSocket>
#include <QJsonObject>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onLogin();
    void onRegister();
    void onExit();
    void onConnected();
    void onReadyRead();
    void onErrorOccurred(QAbstractSocket::SocketError);

private:
    void ensureConnected();
    void sendJson(const QJsonObject &obj);

    Ui::MainWindow *ui;
    QTcpSocket *sock;
    QByteArray buffer;
    QString host = "127.0.0.1";
    quint16 port = 5555;
};

#endif // MAINWINDOW_H
