#include "wlist.h"
#include "ui_wlist.h"

wlist::wlist(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::wlist)
{
    ui->setupUi(this);
    this->setWindowTitle("kakarot");

    socket = new QTcpSocket(this);
    connect(socket, &QTcpSocket::connected,
            this, &wlist::SocketConnected);
    connect(socket, &QTcpSocket::readyRead,
            this, &wlist::readMessage);
    connect(socket, &QTcpSocket::disconnected,
            this, &wlist::soketcon1);

    socket1 = new QTcpSocket(this);
    connect(socket1, &QTcpSocket::connected,
            this, &wlist::Socket1Connected);
    connect(socket1, &QTcpSocket::readyRead,
            this, &wlist::read1Message);
    connect(socket1, &QTcpSocket::disconnected,
            this, &wlist::soketcon2);

    socket2 = new QTcpSocket(this);
    connect(socket2, &QTcpSocket::connected,
            this, &wlist::Socket2Connected);
    connect(socket2, &QTcpSocket::readyRead,
            this, &wlist::read2Message);
    connect(ui->starButton, &QPushButton::clicked,
            this, &wlist::joinBtnClicked);

    connect(ui->backButton, &QPushButton::clicked,
            this, &wlist::backBtnClicked);
    a=15,b=10;
}
void wlist::joinBtnClicked(){
    ty="1";
    socket2->connectToHost("10.10.21.117", 25000);
}
void wlist::read2Message()
{
    QByteArray readData = socket2->readAll();
    QString responseText = QString::fromUtf8(readData).trimmed();
    ui->starButton->setText(responseText);
}
void wlist::Socket2Connected(){
    // 서버에 보낼 JSON 객체 생성
    QJsonObject loginObject;
    loginObject["ty"] = ty;
    loginObject["id"] = userid;
    loginObject["pw"] = userpw;
    loginObject["img"] = img;
    loginObject["ty1"] = "6";
    loginObject["mimg"] = "";
    // QJsonDocument에 JSON 객체를 담고 바이트 배열로 변환
    QJsonDocument doc(loginObject);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);

    // 서버의 요청 형식에 맞게 '요청 타입' + 'JSON 데이터'를 결합
    QByteArray requestData = "4" + jsonData;

    // QTcpSocket의 write() 함수를 사용하여 서버로 데이터 전송
    socket2->write(requestData);
}

void wlist::setup()
{
    for (QPushButton* button : wlistbutooons) {
        if (button) {
            button->deleteLater();
        }
    }
    wlistbutooons.clear(); // 벡터를 비워서 댕글링 포인터 문제 방지

    for (int o=0; o<btcount; o++){
        QPushButton *button = new QPushButton(ui->scrollAreaWidgetContents);
        wlistbutooons.append(button);
        button->setGeometry(a,b,50, 40);
        button->setText(QString::number(o+1)+"화");
        button->show();
        if (a == 15+(55*5)){
            b=b+50;
            a=15;
        }
        else{
            a=a+55;
        }
        ui->scrollAreaWidgetContents->setFixedSize(20+55*6,b+50);
        connect(wlistbutooons.at(o), &QPushButton::clicked,
                this, &wlist::soketcon);
    }
    ty="0";
    socket2->connectToHost("10.10.21.117", 25000);
}
void wlist::readMessage()
{
    // QByteArray 타입의 buffer를 만들고
    QByteArray buffer;

    // 서버에 연결된 socket을 stream으로 연결한다.
    QDataStream socketStream(socket);
    socketStream.setVersion(QDataStream::Qt_5_15);

    // stream으로 데이터를 읽어들이고, buffer로 넘기면
    socketStream.startTransaction();
    socketStream >> buffer;
    if (!socketStream.commitTransaction())
    {
        // 데이터가 전부 도착하지 않았을 경우, 함수를 종료하고 다음 readyRead() 시그널을 기다립니다.
        return;
    }

    // client 에서 보낸 payload(순수한 데이터, 전달 메시지)를
    // buffer에서 처음 128 byte 부분만 읽어들여서 header 에 담고 fileType을 찾는다.
    QString header = buffer.mid(0,128);
    QString fileType = header.split(",")[0].split(":")[1];

    // buffer의 128 byte 이후 부분을
    QByteArray fileData = buffer.mid(128); // 오염 방지
    // fileType이 attachment 라면 파일 수신 로직을 실행하고
    // fileType이 message 라면 문장 수신 로직을 실핸한다.
    if(fileType=="message"){
        c=1;
    }
    if(fileType=="attachment")
    {
        // 파일 전송은, 1)저장될 파일 이름, 2) 파일 확장자 3) 파일 크기 정보가 필요하다.
        QString fileName = header.split(",")[1].split(":")[1];
        QString ext = fileName.split(".")[1];
        // 헤더에서 'fileSize' 부분을 찾아 문자열로 가져옵니다.
        QString size = header.split(",")[2].split(":")[1];
        QString hhcount = header.split(",")[3].split(":")[1].split(";")[0];
        // 이 문자열을 실제 파일 크기(정수)로 변환합니다.
        qint64 expectedSize = size.toLongLong();
        if (buffer.size() < expectedSize) {
            // 만약 받은 데이터가 예상 크기보다 작다면,
            // 아직 파일이 전부 도착하지 않은 것입니다.
            // 더 많은 데이터가 올 때까지 기다립니다.
            qDebug() << "데이터가 아직 불완전하게 도착했습니다. 더 기다립니다...";
            return; // 이 함수를 여기서 끝내고 다음 신호를 기다립니다.
        }

        // 저장될 파일의 경로를 설정하고, 파일 이름과, 확장자를 설정한다.
        QString filePath = QCoreApplication::applicationDirPath() + "/" + fileName;
        // file 객체를 위에서 설정한 경로를 기반으로 연결하고
        QFile file(filePath);

        // file 객체를 열고, buffer에 들어있는 byte를 쓴다(내보낸다. 통신이랑 같다).
        if(file.open(QIODevice::WriteOnly))
        {
            file.write(fileData);
            file.close();
            QString imagePath = QCoreApplication::applicationDirPath() + "/" + fileName;
            // QIcon 객체를 생성합니다.
            QStringList name = fileName.split('.');
            QString imgname = name[0];
            imgyou(imagePath,hhcount.toInt());
            mimg = mimg + "_" + imgname;
        }
    }
}
void wlist::SocketConnected(){
    // 서버에 보낼 JSON 객체 생성
    QJsonObject loginObject;
    loginObject["ty"] = e;
    loginObject["id"] = userid;
    loginObject["pw"] = userpw;
    loginObject["img"] = img;
    loginObject["ty1"] = "3";
    loginObject["mimg"] = mimg;
    QJsonDocument doc(loginObject);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);
    // 서버의 요청 형식에 맞게 '요청 타입' + 'JSON 데이터'를 결합
    QByteArray requestData = "4" + jsonData;
    // QTcpSocket의 write() 함수를 사용하여 서버로 데이터 전송
    socket->write(requestData);
}
void wlist::read1Message()
{
    // QByteArray 타입의 buffer를 만들고
    QByteArray buffer;

    // 서버에 연결된 socket을 stream으로 연결한다.
    QDataStream socketStream(socket1);
    socketStream.setVersion(QDataStream::Qt_5_15);

    // stream으로 데이터를 읽어들이고, buffer로 넘기면
    socketStream.startTransaction();
    socketStream >> buffer;
    if (!socketStream.commitTransaction())
    {
        // 데이터가 전부 도착하지 않았을 경우, 함수를 종료하고 다음 readyRead() 시그널을 기다립니다.
        return;
    }

    // client 에서 보낸 payload(순수한 데이터, 전달 메시지)를
    // buffer에서 처음 128 byte 부분만 읽어들여서 header 에 담고 fileType을 찾는다.
    QString header = buffer.mid(0,128);
    QString fileType = header.split(",")[0].split(":")[1];

    // buffer의 128 byte 이후 부분을
    QByteArray fileData = buffer.mid(128); // 오염 방지
    // fileType이 attachment 라면 파일 수신 로직을 실행하고
    // fileType이 message 라면 문장 수신 로직을 실핸한다.
    if(fileType=="message"){
        c=1;
    }
    if(fileType=="attachment")
    {
        // 파일 전송은, 1)저장될 파일 이름, 2) 파일 확장자 3) 파일 크기 정보가 필요하다.
        QString fileName = header.split(",")[1].split(":")[1];
        QString ext = fileName.split(".")[1];
        // 헤더에서 'fileSize' 부분을 찾아 문자열로 가져옵니다.
        QString size = header.split(",")[2].split(":")[1];
        QString hhcount = header.split(",")[3].split(":")[1].split(";")[0];
        // 이 문자열을 실제 파일 크기(정수)로 변환합니다.
        qint64 expectedSize = size.toLongLong();
        if (buffer.size() < expectedSize) {
            // 만약 받은 데이터가 예상 크기보다 작다면,
            // 아직 파일이 전부 도착하지 않은 것입니다.
            // 더 많은 데이터가 올 때까지 기다립니다.
            qDebug() << "데이터가 아직 불완전하게 도착했습니다. 더 기다립니다...";
            return; // 이 함수를 여기서 끝내고 다음 신호를 기다립니다.
        }

        // 저장될 파일의 경로를 설정하고, 파일 이름과, 확장자를 설정한다.
        QString filePath = QCoreApplication::applicationDirPath() + "/" + fileName;
        // file 객체를 위에서 설정한 경로를 기반으로 연결하고
        QFile file(filePath);

        // file 객체를 열고, buffer에 들어있는 byte를 쓴다(내보낸다. 통신이랑 같다).
        if(file.open(QIODevice::WriteOnly))
        {
            file.write(fileData);
            file.close();
            QString imagePath = QCoreApplication::applicationDirPath() + "/" + fileName;
            // QIcon 객체를 생성합니다.
            QStringList name = fileName.split('.');
            QString imgname = name[0];
            imgyou(imagePath,hhcount.toInt());
            mimg = mimg + "_" + imgname;
        }
    }
}
void wlist::Socket1Connected(){
    // 서버에 보낼 JSON 객체 생성
    QJsonObject loginObject;
    loginObject["ty"] = e;
    loginObject["id"] = userid;
    loginObject["pw"] = userpw;
    loginObject["img"] = img;
    loginObject["ty1"] = "5";
    loginObject["mimg"] = mimg;
    QJsonDocument doc(loginObject);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);
    // 서버의 요청 형식에 맞게 '요청 타입' + 'JSON 데이터'를 결합
    QByteArray requestData = "4" + jsonData;
    // QTcpSocket의 write() 함수를 사용하여 서버로 데이터 전송
    socket1->write(requestData);
}
void wlist::soketcon1(){
    if (c!=1){
        socket1->connectToHost("10.10.21.117", 25000);
    }
}
void wlist::soketcon2(){
    if (c!=1){
        socket1->connectToHost("10.10.21.117", 25000);
    }
}

void wlist::soketcon(){
    this->hide();
    webtoon1 = new webtoon;
    webtoon1->move(this->pos().x(),this->pos().y());
    webtoon1->userid = userid;
    webtoon1->userpw = userpw;
    webtoon1->setup();
    webtoon1->show();
    connect(webtoon1, &webtoon::yes,
            this, &wlist::yes);
    connect(webtoon1, &webtoon::no,
            this, &wlist::no);
    QPushButton *clickedButton = qobject_cast<QPushButton*>(sender());
    // 버튼 포인터가 유효한지 확인합니다.
    if (clickedButton) {
        // mybuttons 리스트를 순회하며 클릭된 버튼을 찾습니다.
        for (int o = 0; o <wlistbutooons.size(); ++o) {
            if (wlistbutooons.at(o) == clickedButton) {
                // 클릭된 버튼의 인덱스를 사용하여 원하는 작업을 수행합니다.
                // 예를 들어, 인덱스 i를 사용해 특정 데이터에 접근할 수 있습니다.
                d=o+1; // 몇화인지 확인용
                break; // 찾았으므로 루프를 종료합니다.
            }
        }
    }
    e = QString::number(d);
}
void wlist::yes(){
    webtoonf1 = new webtoonf;
    webtoonf1->move(webtoon1->pos().x(),webtoon1->pos().y());
    webtoon1->hide();
    delete webtoon1;
    webtoonf1->show();
    connect(webtoonf1, &webtoonf::backBtnClicked,
            this,        &wlist::dBtnClicked);
    connect(this,        &wlist::imgyou,
            webtoonf1, &webtoonf::imgme);
    mimg = "";
    c=0;
    socket->connectToHost("10.10.21.117", 25000);
}
void wlist::no(){
    this->move(webtoon1->pos().x(),webtoon1->pos().y());
    webtoon1->hide();
    delete webtoon1;
    this->show();
}
void wlist::dBtnClicked(){
    webtoonf1->hide();
    this->move(webtoonf1->pos().x(),webtoonf1->pos().y());
    delete webtoonf1;
    this->show();
}
wlist::~wlist()
{
    delete ui;
}
