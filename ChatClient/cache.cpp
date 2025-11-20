#include "cache.h"
#include "ui_cache.h"
#include <QJsonObject>
#include <QJsonDocument>

cache::cache(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::cache)
{
    ui->setupUi(this);
    this->setWindowTitle("kakarot");
    connect(ui->backButton, &QPushButton::clicked,
            this, &cache::backBtnClicked);
    socket = new QTcpSocket(this);
    connect(socket, &QTcpSocket::connected,
            this, &cache::SocketConnected);
    connect(socket, &QTcpSocket::readyRead,
            this, &cache::readMessage);

    socket1 = new QTcpSocket(this);
    connect(socket1, &QTcpSocket::connected,
            this, &cache::Socket1Connected);
    connect(socket1, &QTcpSocket::readyRead,
            this, &cache::read1Message);
}
void cache::setup(){
    socket->connectToHost("10.10.21.117", 25000);
    socket1->connectToHost("10.10.21.117", 25000);
}
void cache::readMessage()
{
    QByteArray readData = socket->readAll();
    QString responseText = QString::fromUtf8(readData).trimmed();
    ui->label_2->setText(responseText);
}
void cache::SocketConnected(){
    // 서버에 보낼 JSON 객체 생성
    QJsonObject loginObject;
    loginObject["id"] = id;
    loginObject["pw"] = pw;
    loginObject["ty"] = "0";
    // QJsonDocument에 JSON 객체를 담고 바이트 배열로 변환
    QJsonDocument doc(loginObject);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);
    // 서버의 요청 형식에 맞게 '요청 타입' + 'JSON 데이터'를 결합
    QByteArray requestData = "6" + jsonData;
    // QTcpSocket의 write() 함수를 사용하여 서버로 데이터 전송
    socket->write(requestData);
}
void cache::read1Message()
{
    QByteArray readData = socket1->readAll();
    QString responseText = QString::fromUtf8(readData).trimmed();
    ui->label_3->setText(responseText);
}
void cache::Socket1Connected(){
    // 서버에 보낼 JSON 객체 생성
    QJsonObject loginObject;
    loginObject["id"] = id;
    loginObject["pw"] = pw;
    loginObject["ty"] = "1";
    // QJsonDocument에 JSON 객체를 담고 바이트 배열로 변환
    QJsonDocument doc(loginObject);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);
    // 서버의 요청 형식에 맞게 '요청 타입' + 'JSON 데이터'를 결합
    QByteArray requestData = "6" + jsonData;
    // QTcpSocket의 write() 함수를 사용하여 서버로 데이터 전송
    socket1->write(requestData);
}

cache::~cache()
{
    delete ui;
}
