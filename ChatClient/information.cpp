#include "information.h"
#include "ui_information.h"
#include <QJsonObject>
#include <QJsonDocument>

information::information(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::information)
{
    ui->setupUi(this);
    this->setWindowTitle("kakarot");
    socket = new QTcpSocket(this);
    connect(ui->backButton, &QPushButton::clicked,
            this, &information::backBtnClicked);

    connect(ui->removeButton, &QPushButton::clicked,
            this, &information::removebt);
    connect(ui->logoutButton, &QPushButton::clicked,
            this, &information::bbackBtnClicked);
    connect(ui->nickButton, &QPushButton::clicked,
            this, &information::joinBtnClicked);

    connect(socket, &QTcpSocket::connected,
            this, &information::SocketConnected);
    connect(socket, &QTcpSocket::readyRead,
            this, &information::readMessage);
}

void information::setup(){
    ty="0";
    socket->connectToHost("10.10.21.117", 25000);
}
void information::joinBtnClicked(){
    ty="1";
    socket->connectToHost("10.10.21.117", 25000);
}
void information::readMessage()
{
    QByteArray readData = socket->readAll();
    QString responseText = QString::fromUtf8(readData).trimmed();
    ui->nicklineEdit->setText(responseText);
}
void information::SocketConnected(){
    // 서버에 보낼 JSON 객체 생성
    QJsonObject loginObject;
    loginObject["id"] = id;
    loginObject["pw"] = pw;
    loginObject["ty"] = ty;
    loginObject["nick"] = ui->nicklineEdit->text();
    // QJsonDocument에 JSON 객체를 담고 바이트 배열로 변환
    QJsonDocument doc(loginObject);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);

    // 서버의 요청 형식에 맞게 '요청 타입' + 'JSON 데이터'를 결합
    QByteArray requestData = "8" + jsonData;

    // QTcpSocket의 write() 함수를 사용하여 서버로 데이터 전송
    socket->write(requestData);
}

void information::removebt(){
    this->hide();
    removemove1 = new removemove;
    removemove1->move(this->pos().x(),this->pos().y());
    removemove1->id=id;
    removemove1->pw=pw;
    removemove1->show();
    connect(removemove1, &removemove::backBtnClicked,
            this,        &information::dremovemovebt);
    connect(removemove1, &removemove::removeBtnClicked,
            this,        &information::ddremovemovebt);
}
void information::dremovemovebt(){
    removemove1->hide();
    this->move(removemove1->pos().x(),removemove1->pos().y());
    delete removemove1;
    this->show();
}
void information::ddremovemovebt(){
    removemove1->hide();
    this->move(removemove1->pos().x(),removemove1->pos().y());
    delete removemove1;
    this->show();
    bbackBtnClicked();
}

information::~information()
{
    delete ui;
}
