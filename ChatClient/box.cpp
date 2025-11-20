#include "box.h"
#include "ui_box.h"
#include <qjsonobject.h>

box::box(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::box)
{
    ui->setupUi(this);
    this->setWindowTitle("kakarot");
    ui->stackedWidget->setCurrentIndex(0);
    connect(ui->homeButto, &QPushButton::clicked,
            this, &box::homeBtnClicked);
    connect(ui->myButton, &QPushButton::clicked,
            this, &box::myBtnClicked);
    connect(ui->newButton, &QPushButton::clicked,
            this, &box::newBtnClicked);
    connect(ui->starButton, &QPushButton::clicked,
            this, &box::starBtnClicked);
    socket = new QTcpSocket(this);
    connect(socket, &QTcpSocket::connected,
            this, &box::SocketConnected);
    connect(socket, &QTcpSocket::readyRead,
            this, &box::readMessage);
}
void box::readMessage()
{
    QByteArray readData = socket->readAll();
    QString responseText = QString::fromUtf8(readData).trimmed();
    ui->label->setText(responseText);
}
void box::SocketConnected(){
    // 서버에 보낼 JSON 객체 생성
    QJsonObject loginObject;
    loginObject["id"] = id;
    loginObject["pw"] = pw;
    // QJsonDocument에 JSON 객체를 담고 바이트 배열로 변환
    QJsonDocument doc(loginObject);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);
    // 서버의 요청 형식에 맞게 '요청 타입' + 'JSON 데이터'를 결합
    QByteArray requestData = "5" + jsonData;
    // QTcpSocket의 write() 함수를 사용하여 서버로 데이터 전송
    socket->write(requestData);
}
void box::BtnClicked(){
    socket->connectToHost("10.10.21.117", 25000);
}
void box::starBtnClicked(){
    ui->stackedWidget->setCurrentIndex(0);
}
void box::newBtnClicked(){
    ui->stackedWidget->setCurrentIndex(1);
}

box::~box()
{
    delete ui;
}
