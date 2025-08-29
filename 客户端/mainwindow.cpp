

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QJsonDocument>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), sock(new QTcpSocket(this)) {
    ui->setupUi(this);

    ui->lineEditPassword->setEchoMode(QLineEdit::Password);

    connect(ui->btnLogin,    &QPushButton::clicked, this, &MainWindow::onLogin);
    connect(ui->btnRegister, &QPushButton::clicked, this, &MainWindow::onRegister);
    connect(ui->btnExit,     &QPushButton::clicked, this, &MainWindow::onExit);

    connect(sock, &QTcpSocket::connected, this, &MainWindow::onConnected);
    connect(sock, &QTcpSocket::readyRead, this, &MainWindow::onReadyRead);
    connect(sock, &QTcpSocket::errorOccurred, this, &MainWindow::onErrorOccurred);
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::ensureConnected() {
    if (sock->state() == QAbstractSocket::ConnectedState) return;
    sock->connectToHost(host, port);
    if (!sock->waitForConnected(2000)) {
        QMessageBox::warning(this, "连接失败", "无法连接到服务器");
    }
}

void MainWindow::onConnected() {
    // 可选：提示连接成功
}

void MainWindow::onLogin() {
    const QString u = ui->lineEditUsername->text().trimmed();
    const QString p = ui->lineEditPassword->text();
    if (u.isEmpty() || p.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入用户名和密码");
        return;
    }
    ensureConnected();
    sendJson({{"action","login"},{"username",u},{"password",p}});
}

void MainWindow::onRegister() {
    const QString u = ui->lineEditUsername->text().trimmed();
    const QString p = ui->lineEditPassword->text();
    if (u.isEmpty() || p.isEmpty()) {
        QMessageBox::warning(this, "提示", "请输入用户名和密码");
        return;
    }
    ensureConnected();
    sendJson({{"action","register"},{"username",u},{"password",p}});
}

void MainWindow::onExit() { QApplication::quit(); }

void MainWindow::sendJson(const QJsonObject &obj) {
    QJsonDocument doc(obj);
    QByteArray out = doc.toJson(QJsonDocument::Compact);
    out.append('\n');
    sock->write(out);
    sock->flush();
}

void MainWindow::onReadyRead() {
    buffer.append(sock->readAll());
    int idx;
    while ((idx = buffer.indexOf('\n')) != -1) {
        QByteArray line = buffer.left(idx);
        buffer.remove(0, idx + 1);
        if (line.trimmed().isEmpty()) continue;

        QJsonParseError err{};
        auto doc = QJsonDocument::fromJson(line, &err);
        if (err.error != QJsonParseError::NoError || !doc.isObject()) {
            QMessageBox::warning(this, "错误", "服务器返回格式错误");
            continue;
        }
        QJsonObject obj = doc.object();
        const QString status = obj.value("status").toString();
        const QString msg = obj.value("message").toString();

        if (status == "ok") {
            QMessageBox::information(this, "成功", msg);
        } else if (status == "fail") {
            QMessageBox::warning(this, "失败", msg);
        } else {
            QMessageBox::critical(this, "错误", msg);
        }
    }
}

void MainWindow::onErrorOccurred(QAbstractSocket::SocketError) {
    QMessageBox::warning(this, "网络错误", sock->errorString());
}
