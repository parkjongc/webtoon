#include "home.h"
#include "ui_home.h"

home::home(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::home)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);
    loginWidget = new LoginWidget();
    connect(loginWidget, &LoginWidget::sig_loginInfo,
            this,        &home::loginInfo);
    loginWidget->show();

    connect(ui->pushButton_box, &QPushButton::clicked,
            this, &home::boxbt);
    connect(ui->pushButton_my, &QPushButton::clicked,
            this, &home::mybt);

    socket = new QTcpSocket(this);
    connect(socket, &QTcpSocket::connected,
            this, &home::SocketConnected);
    connect(socket, &QTcpSocket::readyRead,
            this, &home::readMessage);

    socket1 = new QTcpSocket(this);
    connect(socket1, &QTcpSocket::connected,
            this, &home::Socket1Connected);
    connect(socket1, &QTcpSocket::readyRead,
            this, &home::read1Message);
    connect(socket1, &QTcpSocket::disconnected,
            this, &home::soketcon);

    socket2 = new QTcpSocket(this);
    connect(socket2, &QTcpSocket::connected,
            this, &home::Socket2Connected);
    connect(socket2, &QTcpSocket::readyRead,
            this, &home::read2Message);
    connect(socket2, &QTcpSocket::disconnected,
            this, &home::soketcon1);

    socket3 = new QTcpSocket(this);
    connect(socket3, &QTcpSocket::connected,
            this, &home::Socket3Connected);
    connect(socket3, &QTcpSocket::readyRead,
            this, &home::read3Message);

    connect(ui->pushButton_1, &QPushButton::clicked,
            this, &home::bt1);
    connect(ui->pushButton_2, &QPushButton::clicked,
            this, &home::bt2);
    connect(ui->pushButton_3, &QPushButton::clicked,
            this, &home::bt3);
    connect(ui->pushButton_4, &QPushButton::clicked,
            this, &home::bt4);
    connect(ui->pushButton_5, &QPushButton::clicked,
            this, &home::bt5);
    connect(ui->pushButton_6, &QPushButton::clicked,
            this, &home::bt6);
    connect(ui->pushButton_7, &QPushButton::clicked,
            this, &home::bt7);
    connect(ui->pushButton_8, &QPushButton::clicked,
            this, &home::bt8);
}

void home::loginInfo(QString addr, QString id, QString pw)
{
    ipAddr = addr;
    userid = id;
    userpw = pw;
    socket->connectToHost(ipAddr, 25000);
}
void home::readMessage()
{
    QByteArray readData = socket->readAll();

    QString responseText = QString::fromUtf8(readData).trimmed();
    if (responseText == "0Login successful.") {
        id=userid;
        pw=userpw;
        loginWidget->hide();
        this->move(loginWidget->pos().x(),loginWidget->pos().y());
        delete loginWidget;
        this->window()->show();
        ui->scrollArea->setWidgetResizable(true);
        fremove();
        img = "";
        pg = "scrollAreaWidgetContents";
        c=0,i=0;
        ui->stackedWidget->setCurrentIndex(0);
        a=5,b=10;
        ty = "0";
        socket1->connectToHost(ipAddr, 25000);
    }
}
void home::SocketConnected(){
    // 서버에 보낼 JSON 객체 생성
    QJsonObject loginObject;
    loginObject["id"] = userid;
    loginObject["pw"] = userpw;

    // QJsonDocument에 JSON 객체를 담고 바이트 배열로 변환
    QJsonDocument doc(loginObject);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);

    // 서버의 요청 형식에 맞게 '요청 타입' + 'JSON 데이터'를 결합
    QByteArray requestData = "0" + jsonData;

    // QTcpSocket의 write() 함수를 사용하여 서버로 데이터 전송
    socket->write(requestData);
}

void home::fremove(){
    for (QPushButton* button : mybuttons) {
        if (button) {
            button->deleteLater();
        }
    }
    mybuttons.clear(); // 벡터를 비워서 댕글링 포인터 문제 방지

    for (QLabel* label : mylaber) {
        if (label) {
            label->deleteLater();
        }
    }
    mylaber.clear();
}
void home::bt1(){
    fremove();
    img = "";
    pg = "scrollAreaWidgetContents";
    c=0,i=0;
    ui->stackedWidget->setCurrentIndex(0);
    a=5,b=10;
    ty = "0";
    socket1->connectToHost(ipAddr, 25000);
}
void home::bt2(){
    fremove();
    pg = "scrollAreaWidgetContents_2";
    img = "";
    c=0,i=0;
    ui->stackedWidget->setCurrentIndex(1);
    a=5,b=10;
    ty = "1";
    socket1->connectToHost(ipAddr, 25000);
}
void home::bt3(){
    fremove();
    pg = "scrollAreaWidgetContents_3";
    img = "";
    c=0,i=0;
    ui->stackedWidget->setCurrentIndex(2);
    a=5,b=10;
    ty = "2";
    socket1->connectToHost(ipAddr, 25000);
}
void home::bt4(){
    fremove();
    pg = "scrollAreaWidgetContents_4";
    img = "";
    c=0,i=0;
    ui->stackedWidget->setCurrentIndex(3);
    a=5,b=10;
    ty = "3";
    socket1->connectToHost(ipAddr, 25000);
}
void home::bt5(){
    fremove();
    pg = "scrollAreaWidgetContents_5";
    img = "";
    c=0,i=0;
    ui->stackedWidget->setCurrentIndex(4);
    a=5,b=10;
    ty = "4";
    socket1->connectToHost(ipAddr, 25000);
}
void home::bt6(){
    fremove();
    pg = "scrollAreaWidgetContents_6";
    img = "";
    c=0,i=0;
    ui->stackedWidget->setCurrentIndex(5);
    a=5,b=10;
    ty = "5";
    socket1->connectToHost(ipAddr, 25000);
}
void home::bt7(){
    fremove();
    pg = "scrollAreaWidgetContents_7";
    img = "";
    c=0,i=0;
    ui->stackedWidget->setCurrentIndex(6);
    a=5,b=10;
    ty = "6";
    socket1->connectToHost(ipAddr, 25000);
}
void home::bt8(){
    fremove();
    pg = "scrollAreaWidgetContents_8";
    img = "";
    c=0,i=0;
    ui->stackedWidget->setCurrentIndex(7);
    a=5,b=10;
    ty = "7";
    socket1->connectToHost(ipAddr, 25000);
}
void home::soketcon(){
    if (c!=1){
        socket2->connectToHost(ipAddr, 25000);
    }
}
void home::soketcon1(){
    if (c!=1){
        socket2->connectToHost(ipAddr, 25000);
    }
}
void home::read1Message()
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
        QString size = header.split(",")[2].split(":")[1].split(";")[0];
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
            QString imagePath = QCoreApplication::applicationDirPath() + "/" + fileName;
            // QIcon 객체를 생성합니다.
            QStringList name = fileName.split('.');
            QString imgname = name[0];
            file.write(fileData);
            cbt(imagePath,imgname);
            file.close();
        }
    }
}
void home::Socket1Connected(){
    // 서버에 보낼 JSON 객체 생성
    QJsonObject loginObject;
    loginObject["ty"] = ty;
    loginObject["id"] = userid;
    loginObject["pw"] = userpw;
    loginObject["img"] = "";
    loginObject["ty1"] = "0";
    QJsonDocument doc(loginObject);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);
    // 서버의 요청 형식에 맞게 '요청 타입' + 'JSON 데이터'를 결합
    QByteArray requestData = "4" + jsonData;
    // QTcpSocket의 write() 함수를 사용하여 서버로 데이터 전송
    socket1->write(requestData);
}

void home::read2Message()
{
    // QByteArray 타입의 buffer를 만들고
    QByteArray buffer;

    // 서버에 연결된 socket을 stream으로 연결한다.
    QDataStream socketStream(socket2);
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
        QString size = header.split(",")[2].split(":")[1].split(";")[0];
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
            QString imagePath = QCoreApplication::applicationDirPath() + "/" + fileName;
            // QIcon 객체를 생성합니다.
            QStringList name = fileName.split('.');
            QString imgname = name[0];
            file.write(fileData);
            cbt(imagePath,imgname);
            file.close();
        }
    }
}
void home::Socket2Connected(){
    // 서버에 보낼 JSON 객체 생성
    QJsonObject loginObject;
    loginObject["ty"] = ty;
    loginObject["id"] = userid;
    loginObject["pw"] = userpw;
    loginObject["img"] = img;
    loginObject["ty1"] = "1";
    QJsonDocument doc(loginObject);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);
    // 서버의 요청 형식에 맞게 '요청 타입' + 'JSON 데이터'를 결합
    QByteArray requestData = "4" + jsonData;
    // QTcpSocket의 write() 함수를 사용하여 서버로 데이터 전송
    socket2->write(requestData);
}

void home::read3Message()
{
    QByteArray readData = socket3->readAll();
    QString responseText = QString::fromUtf8(readData).trimmed();
    int episod=responseText.toInt();
    this->hide();
    wlist1 = new wlist();
    wlist1->move(this->pos().x(),this->pos().y());
    wlist1->img=img;
    wlist1->userid=userid;
    wlist1->userpw=userpw;
    wlist1->btcount = episod;
    wlist1->setup();
    wlist1->show();
    connect(wlist1, &wlist::backBtnClicked,
            this,        &home::dwlistBtnClicked);
}
void home::dwlistBtnClicked(){
    wlist1->hide();
    this->move(wlist1->pos().x(),wlist1->pos().y());
    delete wlist1;
    this->show();
}

void home::Socket3Connected(){
    // 서버에 보낼 JSON 객체 생성
    QJsonObject loginObject;
    loginObject["ty"] = ty;
    loginObject["id"] = userid;
    loginObject["pw"] = userpw;
    loginObject["img"] = img;
    loginObject["ty1"] = "2";
    QJsonDocument doc(loginObject);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);
    // 서버의 요청 형식에 맞게 '요청 타입' + 'JSON 데이터'를 결합
    QByteArray requestData = "4" + jsonData;
    // QTcpSocket의 write() 함수를 사용하여 서버로 데이터 전송
    socket3->write(requestData);
}
void home::soketcon2(){
    QPushButton *clickedButton = qobject_cast<QPushButton*>(sender());
    // 버튼 포인터가 유효한지 확인합니다.
    if (clickedButton) {
        // mybuttons 리스트를 순회하며 클릭된 버튼을 찾습니다.
        for (int o = 0; o < mybuttons.size(); ++o) {
            if (mybuttons.at(o) == clickedButton) {
                // 클릭된 버튼의 인덱스를 사용하여 원하는 작업을 수행합니다.
                // 예를 들어, 인덱스 i를 사용해 특정 데이터에 접근할 수 있습니다.
                i=o;
                break; // 찾았으므로 루프를 종료합니다.
            }
        }
    }
    img=mylaber.at(i)->text();
    socket3->connectToHost(ipAddr, 25000);
}

void home::cbt(QString imagePath,QString imgname){
    QIcon buttonIcon(imagePath);
    // QPushButton에 아이콘을 설정합니다.
    QWidget *parentWidget = this->findChild<QWidget*>(pg);
    QPushButton *button = new QPushButton(parentWidget);
    mybuttons.append(button);
    button->setIcon(buttonIcon);
    button->setIconSize(QSize(90, 160));
    button->setFixedSize(90,160);
    button->move(a,b);
    button->setStyleSheet("border: none; background-color: #F5F5F5;");
    button->show();
    QLabel *laber = new QLabel(parentWidget);
    mylaber.append(laber);
    laber->setGeometry(a,b+165,90,20);
    laber->setText(imgname);
    laber->show();
    laber->setAlignment(Qt::AlignHCenter);
    if (a == 5+100+100){
        b=b+190;
        a=5;
    }
    else{
        a=a+100;
    }
    parentWidget->setFixedSize(100+100+100,b+190);
    img = img + "_" + imgname;
    connect(mybuttons.at(i), &QPushButton::clicked,
            this, &home::soketcon2);
    i++;
}

void home::mybt(){
    this->hide();
    my1 = new my;
    my1->move(this->pos().x(),this->pos().y());
    my1->id = id;
    my1->pw = pw;
    my1->show();
    connect(my1, &my::homeBtnClicked,
            this,        &home::dmybt);
    connect(my1, &my::boxBtnClicked,
            this,        &home::dmyboxbt);
    connect(my1, &my::dhomeBtnClicked,
            this,        &home::ddmybt);
}
void home::dmybt(){
    my1->hide();
    this->move(my1->pos().x(),my1->pos().y());
    delete my1;
    this->show();
}
void home::ddmybt(){
    ui->stackedWidget->setCurrentIndex(0);
    loginWidget = new LoginWidget();
    loginWidget->move(my1->pos().x(),my1->pos().y());
    connect(loginWidget, &LoginWidget::sig_loginInfo,
            this,        &home::loginInfo);
    loginWidget->show();
    my1->hide();
    delete my1;
}
void home::dmyboxbt(){
    my1->hide();
    box1 = new box;
    box1->move(my1->pos().x(),my1->pos().y());
    delete my1;
    box1->id = id;
    box1->pw = pw;
    box1->BtnClicked();
    box1->show();
    connect(box1, &box::homeBtnClicked,
            this,        &home::dboxbt);
    connect(box1, &box::myBtnClicked,
            this,        &home::dboxmybt);
}

void home::boxbt(){
    this->hide();
    box1 = new box;
    box1->move(this->pos().x(),this->pos().y());
    box1->id = id;
    box1->pw = pw;
    box1->BtnClicked();
    box1->show();
    connect(box1, &box::homeBtnClicked,
            this,        &home::dboxbt);
    connect(box1, &box::myBtnClicked,
            this,        &home::dboxmybt);
}
void home::dboxbt(){
    box1->hide();
    this->move(box1->pos().x(),box1->pos().y());
    delete box1;
    this->show();
}
void home::dboxmybt(){
    box1->hide();
    my1 = new my;
    my1->move(box1->pos().x(),box1->pos().y());
    delete box1;
    my1->id = id;
    my1->pw = pw;
    my1->show();
    connect(my1, &my::homeBtnClicked,
            this,        &home::dmybt);
    connect(my1, &my::boxBtnClicked,
            this,        &home::dmyboxbt);
    connect(my1, &my::dhomeBtnClicked,
            this,        &home::ddmybt);
}

home::~home()
{
    delete ui;
}
