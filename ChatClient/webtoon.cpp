#include "webtoon.h"
#include "ui_webtoon.h"

webtoon::webtoon(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::webtoon)
{
    ui->setupUi(this);
    this->setWindowTitle("kakarot");
    socket = new QTcpSocket(this);
    connect(socket, &QTcpSocket::connected,
            this, &webtoon::SocketConnected);
    connect(socket, &QTcpSocket::readyRead,
            this, &webtoon::readMessage);
    connect(ui->yespushButton, &QPushButton::clicked,
            this, &webtoon::yes1);
    connect(ui->nopushButton, &QPushButton::clicked,
            this, &webtoon::no1);
    connect(ui->yespushButton, &QPushButton::clicked, this, &webtoon::yes1);
    connect(ui->nopushButton, &QPushButton::clicked, this, &webtoon::no1);
}
// yes 버튼이 눌리면 이 슬롯이 실행되고, 시그널을 보냅니다.
void webtoon::yes1()
{
    emit yes();
}

// no 버튼이 눌리면 이 슬롯이 실행되고, 시그널을 보냅니다.
void webtoon::no1()
{
    emit no();
}
void webtoon::readMessage()
{
    QByteArray readData = socket->readAll();
    responseText = QString::fromUtf8(readData).trimmed();
    ui->mylabel->setText("보유 캐시 : " + responseText + "원");
}
void webtoon::setup(){
    socket->connectToHost("10.10.21.117", 25000);
}
void webtoon::SocketConnected(){
    // 서버에 보낼 JSON 객체 생성
    QJsonObject loginObject;
    loginObject["ty"] = "";
    loginObject["id"] = userid;
    loginObject["pw"] = userpw;
    loginObject["img"] = "";
    loginObject["ty1"] = "4";
    QJsonDocument doc(loginObject);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);
    // 서버의 요청 형식에 맞게 '요청 타입' + 'JSON 데이터'를 결합
    QByteArray requestData = "4" + jsonData;
    // QTcpSocket의 write() 함수를 사용하여 서버로 데이터 전송
    socket->write(requestData);
}

webtoon::~webtoon()
{
    delete ui;
}
