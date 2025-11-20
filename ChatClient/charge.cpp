#include "charge.h"
#include "ui_charge.h"
#include <QJsonObject>
#include <QJsonDocument>

charge::charge(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::charge)
{
    ui->setupUi(this);
    this->setWindowTitle("kakarot");
    socket = new QTcpSocket(this);
    ui->moneylabel->setText("1000원");
    cache = "1000";
    connect(ui->backButton, &QPushButton::clicked,
            this, &charge::backBtnClicked);

    connect(ui->pushButton10man, &QPushButton::clicked,
            this, &charge::BtnClicked10man);
    connect(ui->pushButton5man, &QPushButton::clicked,
            this, &charge::BtnClicked5man);
    connect(ui->pushButton1man, &QPushButton::clicked,
            this, &charge::BtnClicked1man);
    connect(ui->pushButton5chan, &QPushButton::clicked,
            this, &charge::BtnClicked5chan);
    connect(ui->pushButton1chan, &QPushButton::clicked,
            this, &charge::BtnClicked1chan);

    connect(ui->chargeButton, &QPushButton::clicked,
            this, &charge::joinBtnClicked);

    connect(socket, &QTcpSocket::connected,
            this, &charge::SocketConnected);
    connect(socket, &QTcpSocket::readyRead,
            this, &charge::readMessage);
}
void charge::BtnClicked10man(){
    ui->moneylabel->setText("100000원");
    cache = "100000";
}
void charge::BtnClicked5man(){
    ui->moneylabel->setText("50000원");
    cache = "50000";
}
void charge::BtnClicked1man(){
    ui->moneylabel->setText("10000원");
    cache = "10000";
}
void charge::BtnClicked5chan(){
    ui->moneylabel->setText("5000원");
    cache = "5000";
}
void charge::BtnClicked1chan(){
    ui->moneylabel->setText("1000원");
    cache = "1000";
}
void charge::joinBtnClicked(){
    socket->connectToHost("10.10.21.117", 25000);
}
void charge::readMessage()
{
    QByteArray readData = socket->readAll();
    QString responseText = QString::fromUtf8(readData).trimmed();
    ui->moneylabel->setText(responseText);
}
void charge::SocketConnected(){
    // 서버에 보낼 JSON 객체 생성
    QJsonObject loginObject;
    loginObject["id"] = id;
    loginObject["pw"] = pw;
    loginObject["cache"] = cache;

    // QJsonDocument에 JSON 객체를 담고 바이트 배열로 변환
    QJsonDocument doc(loginObject);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);

    // 서버의 요청 형식에 맞게 '요청 타입' + 'JSON 데이터'를 결합
    QByteArray requestData = "7" + jsonData;

    // QTcpSocket의 write() 함수를 사용하여 서버로 데이터 전송
    socket->write(requestData);
}

charge::~charge()
{
    delete ui;
}
