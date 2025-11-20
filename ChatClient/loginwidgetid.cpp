#include "loginwidgetid.h"
#include "ui_loginwidgetid.h"
#include <QJsonObject>
#include <QJsonDocument>

loginwiget_id::loginwiget_id(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::loginwiget_id)
{
    ui->setupUi(this);
    this->setWindowTitle("kakarot");

    socket = new QTcpSocket(this);
    connect(ui->backButton, &QPushButton::clicked,
            this, &loginwiget_id::backBtnClicked);

    connect(ui->idButton, &QPushButton::clicked,
            this, &loginwiget_id::joinBtnClicked);

    connect(socket, &QTcpSocket::connected,
            this, &loginwiget_id::SocketConnected);
    connect(socket, &QTcpSocket::readyRead,
            this, &loginwiget_id::readMessage);
}
void loginwiget_id::joinBtnClicked(){
    socket->connectToHost("10.10.21.117", 25000);
}
void loginwiget_id::readMessage()
{
    QByteArray readData = socket->readAll();
    QString responseText = QString::fromUtf8(readData).trimmed();
    ui->loglabel->setText(responseText);
}
void loginwiget_id::SocketConnected(){
    // 서버에 보낼 JSON 객체 생성
    QJsonObject loginObject;
    loginObject["name"] = ui->namelineEdit->text();
    loginObject["birthdate"] = ui->bdaydateEdit->text();
    loginObject["phone"] = ui->ponlineEdit->text();

    // QJsonDocument에 JSON 객체를 담고 바이트 배열로 변환
    QJsonDocument doc(loginObject);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);

    // 서버의 요청 형식에 맞게 '요청 타입' + 'JSON 데이터'를 결합
    QByteArray requestData = "2" + jsonData;

    // QTcpSocket의 write() 함수를 사용하여 서버로 데이터 전송
    socket->write(requestData);
}
loginwiget_id::~loginwiget_id()
{
    delete ui;
}
