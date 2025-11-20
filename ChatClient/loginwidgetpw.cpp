#include "loginwidgetpw.h"
#include "ui_loginwidgetpw.h"
#include <QJsonObject>
#include <QJsonDocument>

loginwiget_pw::loginwiget_pw(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::loginwiget_pw)
{
    ui->setupUi(this);
    this->setWindowTitle("kakarot");

    socket = new QTcpSocket(this);
    connect(ui->backButton, &QPushButton::clicked,
            this, &loginwiget_pw::backBtnClicked);

    connect(ui->pwButton, &QPushButton::clicked,
            this, &loginwiget_pw::joinBtnClicked);
    connect(socket, &QTcpSocket::connected,
            this, &loginwiget_pw::SocketConnected);
    connect(socket, &QTcpSocket::readyRead,
            this, &loginwiget_pw::readMessage);
}
void loginwiget_pw::joinBtnClicked(){
    socket->connectToHost("10.10.21.117", 25000);
}
void loginwiget_pw::readMessage()
{
    QByteArray readData = socket->readAll();
    QString responseText = QString::fromUtf8(readData).trimmed();
    ui->loglabel->setText(responseText);
}
void loginwiget_pw::SocketConnected(){
    // 서버에 보낼 JSON 객체 생성
    QJsonObject loginObject;
    loginObject["id"] = ui->joinlineEdit->text();
    loginObject["name"] = ui->namelineEdit->text();
    loginObject["birthdate"] = ui->bdaydateEdit->text();
    loginObject["phone"] = ui->ponlineEdit->text();
    loginObject["newpass"] = ui->newpasslineEdit->text();
    // QJsonDocument에 JSON 객체를 담고 바이트 배열로 변환
    QJsonDocument doc(loginObject);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);

    // 서버의 요청 형식에 맞게 '요청 타입' + 'JSON 데이터'를 결합
    QByteArray requestData = "3" + jsonData;

    // QTcpSocket의 write() 함수를 사용하여 서버로 데이터 전송
    socket->write(requestData);
}
loginwiget_pw::~loginwiget_pw()
{
    delete ui;
}
