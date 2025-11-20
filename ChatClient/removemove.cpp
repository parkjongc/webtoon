#include "removemove.h"
#include "ui_removemove.h"
#include <QJsonObject>
#include <QJsonDocument>
#include <QTimer>

removemove::removemove(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::removemove)
{
    ui->setupUi(this);
    this->setWindowTitle("kakarot");
    socket = new QTcpSocket(this);
    connect(socket, &QTcpSocket::connected,
            this, &removemove::SocketConnected);
    connect(socket, &QTcpSocket::readyRead,
            this, &removemove::readMessage);
    connect(ui->backButton, &QPushButton::clicked,
            this, &removemove::backBtnClicked);
    connect(ui->removeButton, &QPushButton::clicked,
            this, &removemove::rremoveBtnClicked);
}
void removemove::readMessage()
{
    QByteArray readData = socket->readAll();
    QString responseText = QString::fromUtf8(readData).trimmed();
    if (responseText == "yes"){
        rrremoveBtnClicked();
    }
    else{
        ui->label->setText("삭제 실패");
    }
}
void removemove::SocketConnected(){
    // 서버에 보낼 JSON 객체 생성
    QJsonObject loginObject;
    loginObject["id"] = id;
    loginObject["pw"] = pw;
    // QJsonDocument에 JSON 객체를 담고 바이트 배열로 변환
    QJsonDocument doc(loginObject);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);
    // 서버의 요청 형식에 맞게 '요청 타입' + 'JSON 데이터'를 결합
    QByteArray requestData = "9" + jsonData;
    // QTcpSocket의 write() 함수를 사용하여 서버로 데이터 전송
    socket->write(requestData);
}
void removemove::rremoveBtnClicked(){
    socket->connectToHost("10.10.21.117", 25000);
}
void removemove::rrremoveBtnClicked(){
    QTimer::singleShot(500, this, [=]() {
        removeBtnClicked();
    });
}
removemove::~removemove()
{
    delete ui;
}
