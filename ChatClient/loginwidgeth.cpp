#include "loginwidgeth.h"
#include "ui_loginwidgeth.h"
#include <QJsonObject>
#include <QJsonDocument>

loginwidget_h::loginwidget_h(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::loginwidget_h)
{
    ui->setupUi(this);
    this->setWindowTitle("kakarot");

    socket = new QTcpSocket(this);

    connect(ui->backButton, &QPushButton::clicked,
            this, &loginwidget_h::backBtnClicked);

    connect(ui->joinButton, &QPushButton::clicked,
            this, &loginwidget_h::joinBtnClicked);

    connect(socket, &QTcpSocket::connected,
            this, &loginwidget_h::SocketConnected);
    connect(socket, &QTcpSocket::readyRead,
            this, &loginwidget_h::readMessage);
}

void loginwidget_h::joinBtnClicked(){
    socket->connectToHost("10.10.21.117", 25000);
}
void loginwidget_h::readMessage()
{
    QByteArray readData = socket->readAll();
    QString responseText = QString::fromUtf8(readData).trimmed();
    ui->loglabel->setText(responseText);
}
void loginwidget_h::SocketConnected(){
    // 서버에 보낼 JSON 객체 생성
    QJsonObject loginObject;
    loginObject["id"] = ui->joinlineEdit->text();
    loginObject["pw"] = ui->pwlineEdit->text();
    loginObject["name"] = ui->namelineEdit->text();
    loginObject["birth"] = ui->bdaydateEdit->text();
    loginObject["phone"] = ui->ponlineEdit->text();
    loginObject["nickname"] = ui->nicklineEdit->text();

    // QJsonDocument에 JSON 객체를 담고 바이트 배열로 변환
    QJsonDocument doc(loginObject);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);

    // 서버의 요청 형식에 맞게 '요청 타입' + 'JSON 데이터'를 결합
    QByteArray requestData = "1" + jsonData;

    // QTcpSocket의 write() 함수를 사용하여 서버로 데이터 전송
    socket->write(requestData);
}
loginwidget_h::~loginwidget_h()
{
    delete ui;
}
