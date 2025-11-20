#include "widget.h"
#include "./ui_widget.h"

#include <QtNetwork/QNetworkInterface>
#include <QMessageBox>
#include <QTime>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTcpSocket>
#include <QFile>
#include <QFileDialog>
#include <QStandardPaths>
#include <QThread>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    initialize();
    if (!initializeDatabase()) {
        qDebug() << "[FATAL] DB 연결 실패";
        // 원하시면 라벨에도 표시:
    } else {
        qDebug() << "DB 연결 성공";
    }
}

bool Widget::initializeDatabase()
{
    const QString kConn = QStringLiteral("main-conn");
    if (QSqlDatabase::contains(kConn))
        db = QSqlDatabase::database(kConn);
    else
        db = QSqlDatabase::addDatabase(QStringLiteral("QMYSQL"), kConn);

    db.setHostName("localhost");
    db.setPort(3306);
    db.setDatabaseName("webtoon");
    db.setUserName("root");
    db.setPassword("1234");

    if (!db.open()) {
        if (ui->labelStatus) {
            ui->labelStatus->setText(
                ui->labelStatus->text()
                + QString("DB 연결 실패: %1\n").arg(db.lastError().text()));
        }
        return false;
    }
    if (ui->labelStatus) {
        ui->labelStatus->setText(ui->labelStatus->text() + "DB 연결 성공\n");
    }
    return true;
}

void Widget::initialize()
{
    QHostAddress hostAddr; // IP주소를 저장할 객체
    QList<QHostAddress> ipList = QNetworkInterface::allAddresses(); // 시스템의 모든 IP주소 목록을 가져옴

    for (int i = 0; i < ipList.size(); ++i) { // 127.0.0.1 IP가아닌 주소를 찾음
        if (ipList.at(i) != QHostAddress::LocalHost &&
            ipList.at(i).toIPv4Address()) {
            hostAddr = ipList.at(i); // 유효 ip 찾아 저장
            break;
        }
    }

    if (hostAddr.toString().isEmpty()) // 유효한 IP주소를 찾지 못하면 lovalhost사용
        hostAddr = QHostAddress(QHostAddress::LocalHost);

    tcpServer = new QTcpServer(this); // tcp 서버 객체 생성
    if (!tcpServer->listen(hostAddr, 25000)) { // 서버를 시작하고 지정된 IP와 포트번호에서 연결 기다림
        QMessageBox::critical(this, tr("TCP Server"),
                              tr("Cannot start the server, Error: %1.")
                              .arg(tcpServer->errorString())); // 서버 시작 실패시 오류 메시지 출력
        close(); // 창 닫기
        return;
    }

    ui->labelStatus->setText(tr("Server running \n\n" // 서버가 실행 중임을 UI라벨에 표시
                                "IP : %1\n"
                                "PORT : %2\n")
                                 .arg(hostAddr.toString())
                                 .arg(tcpServer->serverPort()));

    connect(tcpServer, SIGNAL(newConnection()), this, SLOT(newConnection())); // 새로운 연결 요청이 오면

    ui->connMsgEdit->clear();
}

void Widget::newConnection()
{
    QTcpSocket *clientConnection = tcpServer->nextPendingConnection(); // 대기 중인 다음 클라이언트 연결을 가져옴
    connect(clientConnection, &QTcpSocket::readyRead, this, &Widget::readData);
    connect(clientConnection, SIGNAL(disconnected()), // 클라이언트 연결이 끊어지면 소켓 객체를 메모리에서 자동 삭제하도록 연결
            clientConnection, SLOT(deleteLater()));
    QString currTime = QTime::currentTime().toString("hh:mm:ss");
    QString logMsg = QString("New client connected (%1)").arg(currTime);
    ui->connMsgEdit->append(logMsg);
}
void Widget::readData()
{
    // 시그널을 보낸 객체(여기서는 클라이언트 소켓)를 가져옵니다.
    QTcpSocket *clientConnection = qobject_cast<QTcpSocket*>(sender());
    if (!clientConnection) return;

    // 클라이언트 소켓에서 사용 가능한 모든 데이터를 읽어옵니다.
    QByteArray receivedData = clientConnection->readAll();
    QString receivedText = QString::fromUtf8(receivedData).trimmed();

    if (receivedText.isEmpty()) {
        clientConnection->disconnectFromHost();
        return;
    }

    // 현재 시간과 받은 데이터를 로그로 출력합니다.
    QString currTime = QTime::currentTime().toString("hh:mm:ss");
    QString logMsg = QString("Received Data (%1): %2").arg(currTime).arg(receivedText);
    ui->connMsgEdit->append(logMsg);

    QString requestType = receivedText.left(1);
    QString content = receivedText.mid(1);
    QString responseMessage;

    // switch 문을 사용하여 요청 타입을 처리합니다. (기존 로직 그대로)
    switch (requestType.toInt()) {
    case 0: { // 로그인
        QJsonDocument doc = QJsonDocument::fromJson(content.toUtf8());
        if (!doc.isNull() && doc.isObject()) {
            QJsonObject obj = doc.object();
            QString id = obj.value("id").toString();
            QString pw = obj.value("pw").toString();

            QSqlQuery query(db);

            // SQL 쿼리 준비 (PreparedStatement)
            query.prepare("SELECT COUNT(*) FROM webtoon.member WHERE user_id = :user_id AND password = SHA2(:password, 256) and yes = 0");
            query.bindValue(":user_id", id);
            query.bindValue(":password", pw);

            if (query.exec()) {
                query.next(); // 쿼리 결과로 이동
                if (query.value(0).toInt() > 0) {
                    responseMessage = "0Login successful.";
                } else {
                    responseMessage = "0Login failed: Invalid ID or password.";
                }
            } else {
                // 실패 시 오류 로그 출력
                qDebug() << "DB 조회 실패:" << query.lastError().text();
                responseMessage = "0Login failed: Database error.";
            }
        } else {
            responseMessage = "0Login failed: Invalid JSON format.";
        }
        break;
    }
    case 1: { // 회원가입
        QJsonDocument doc = QJsonDocument::fromJson(content.toUtf8());
        if (!doc.isNull() && doc.isObject()) {
            QJsonObject obj = doc.object();
            QString id = obj.value("id").toString();
            QString pw = obj.value("pw").toString();
            QString name = obj.value("name").toString();
            QString nickname = obj.value("nickname").toString();
            QString birth = obj.value("birth").toString();
            QString phone = obj.value("phone").toString();


            QSqlQuery query(db);

            // SQL 쿼리 준비 (PreparedStatement)
            query.prepare("INSERT INTO webtoon.member (user_id, password, name, nickname, date_of_birth, phone_number, join_date, yes) "
                          "VALUES (:user_id, SHA2(:password, 256), :name, :nickname, :date_of_birth, :phone_number, :join_date, 0)");

            QDate dateOfBirth = QDate::fromString(birth.trimmed(), "yyyy-MM-dd");

            // 쿼리에 값 바인딩
            query.bindValue(":user_id", id);
            query.bindValue(":password", pw);
            query.bindValue(":name", name);
            query.bindValue(":nickname", nickname);
            query.bindValue(":date_of_birth", dateOfBirth);
            query.bindValue(":phone_number", phone);
            query.bindValue(":join_date", QDateTime::currentDateTime());

            if (query.exec()) {
                QSqlQuery cacheQuery(db);
                cacheQuery.prepare("SELECT member_id FROM webtoon.member WHERE user_id = :user_id AND password = SHA2(:password, 256)");
                cacheQuery.bindValue(":user_id", id);
                cacheQuery.bindValue(":password", pw);
                if (cacheQuery.exec() && cacheQuery.next()){
                    QString youid = cacheQuery.value(0).toString();
                    query.prepare("INSERT INTO webtoon.cache (member_id, user_cache, user_list) VALUES (:member_id, 0, 0)");
                    query.bindValue(":member_id", youid);
                    if (query.exec()) { // This INSERT was successful
                        responseMessage = "회원가입 성공";
                    } else {
                        responseMessage = "캐시 테이블 삽입 실패"; // More specific error message
                        qDebug() << "캐시 테이블 삽입 실패:" << query.lastError().text();
                    }
                } else {
                    responseMessage = "member_id 조회 실패"; // More specific error message
                    qDebug() << "member_id 조회 실패:" << query.lastError().text();
                }
            } else {
                // The initial INSERT query failed
                responseMessage = "회원가입 실패";
                qDebug() << "DB 삽입 실패:" << query.lastError().text();
            }
        }
        break;
    }
    case 2: { // 아이디 찾기
        QJsonDocument doc = QJsonDocument::fromJson(content.toUtf8());
        if (!doc.isNull() && doc.isObject()) {
            QJsonObject obj = doc.object();
            QString name = obj.value("name").toString();
            QString birthdate = obj.value("birthdate").toString();
            QString phone = obj.value("phone").toString();
            QSqlQuery query(db);
            QString yyyy = "SELECT user_id FROM webtoon.member WHERE name = '"+name+"' AND date_of_birth = '"+birthdate+"' AND phone_number = '"+phone+"'";
            query.prepare(yyyy);
            if (query.exec()) {
                if (query.next()) {
                    // ID를 찾았을 경우
                    QString foundId = query.value(0).toString();
                    responseMessage = "id:"+foundId;
                    qDebug() << "ID 찾기 성공: " << foundId;
                } else {
                    // 일치하는 ID가 없는 경우
                    responseMessage = "일치하는 아이디가 없습니다";
                    qDebug() << "ID 찾기 실패: 일치하는 정보 없음";
                }
            } else {
                // 쿼리 실행 실패 시 오류 처리
                responseMessage = "퀴리문 실패";
                qDebug() << "쿼리 실행 실패: " << query.lastError().text();
            }
        } else {
            responseMessage = "아이디 찾기 실패";
        }
        break;
    }
    case 3: { // 비밀번호 변경
        QJsonDocument doc = QJsonDocument::fromJson(content.toUtf8());
        if (!doc.isNull() && doc.isObject()) {
            QJsonObject obj = doc.object();
            QString id = obj.value("id").toString();
            QString name = obj.value("name").toString();
            QString birthdate = obj.value("birthdate").toString();
            QString phone = obj.value("phone").toString();
            QString newpass = obj.value("newpass").toString();
            QSqlQuery query(db);
            QString yyyy = "SELECT user_id FROM webtoon.member WHERE name = '"+name+"' AND date_of_birth = '"+birthdate+"' AND phone_number = '"+phone+"' AND user_id = '"+id+"'";
            query.prepare(yyyy);

            if (query.exec()) {
                if (query.next()) {
                    // 2. 사용자 정보가 일치하면 비밀번호 업데이트 (UPDATE)
                    query.prepare("UPDATE member SET password = SHA2(:newpass, 256) WHERE user_id = :user_id");
                    query.bindValue(":newpass", newpass);
                    query.bindValue(":user_id", id);

                    if (query.exec()) {
                        responseMessage = "3변경 성공.";
                        qDebug() << "비밀번호 재설정 성공: " << id;
                    } else {
                        responseMessage = "3실패.";
                        qDebug() << "비밀번호 재설정 실패 (DB 업데이트 오류):" << query.lastError().text();
                    }
                } else {
                    // 일치하는 사용자 정보가 없는 경우
                    responseMessage = "3일치하는 정보 없음.";
                    qDebug() << "비밀번호 재설정 실패: 일치하는 사용자 정보 없음";
                }
            } else {
                // 쿼리 실행 실패
                responseMessage = "변경 실패";
                qDebug() << "쿼리 실행 실패: " << query.lastError().text();
            }
        } else {
            responseMessage = "변경 실패";
        }
        break;
    }
    case 4: {//웹툰 이미지 보내기
        QJsonDocument doc = QJsonDocument::fromJson(content.toUtf8());
        if (!doc.isNull() && doc.isObject()) {
            QJsonObject obj = doc.object();
            QString ty = obj.value("ty").toString();
            QString id = obj.value("id").toString();
            QString pw = obj.value("pw").toString();
            QString img = obj.value("img").toString();
            QString tyty = obj.value("ty1").toString();
            QString mimg = obj.value("mimg").toString();
            QSqlQuery query(db);
            query.prepare("SELECT member_id FROM webtoon.member WHERE user_id = :user_id AND password = SHA2(:password, 256)");
            query.bindValue(":user_id", id);
            query.bindValue(":password", pw);
            if (query.exec() && query.next()) {
                if(tyty == "0"){
                    if (ty=="0"){
                        query.prepare("SELECT COUNT(*) FROM webtoon.webtoon");
                    }
                    else{
                        query.prepare("SELECT COUNT(*) FROM webtoon.webtoon WHERE release_day = :what");
                        query.bindValue(":what", ty);
                    }
                    if (query.exec() && query.next()) {
                        int count = query.value(0).toInt();
                        if (ty=="0"){
                            query.prepare("SELECT thumbnail_url FROM webtoon.webtoon");
                        }
                        else{
                            query.prepare("SELECT thumbnail_url FROM webtoon.webtoon WHERE release_day = :what");
                            query.bindValue(":what", ty);
                        }
                        if (query.exec()){
                            while (query.next()) {
                                QString imgy = query.value(0).toString();
                                // 파일 경로 가져오고, 경로 문제시 경고 출력
                                QString filePath = imgy;
                                // 전송 할 file 객체를 경로 지정해서 열고
                                QFile m_file(filePath);
                                if(m_file.open(QIODevice::ReadOnly))
                                {
                                    // file 이름을 가져오고
                                    QFileInfo fileInfo(m_file.fileName());
                                    QString fileName(fileInfo.fileName());
                                    // stream으로 보내는데
                                    QDataStream socketStream(clientConnection);
                                    socketStream.setVersion(QDataStream::Qt_5_15);

                                    // 헤더 부분에 fileType을 attachment로 설정한다.
                                    QByteArray header;
                                    header.prepend(QString("fileType:attachment,fileName:%1,fileSize:%2;").arg(fileName).arg(m_file.size()).toUtf8());
                                    header.resize(128);

                                    // QByteArray에 file을 byte로 할당하고
                                    QByteArray byteArray = m_file.readAll();
                                    // header 정보를 앞에 넣어준다.
                                    byteArray.prepend(header);
                                    // stream으로 byteArray 정보 전송
                                    socketStream << byteArray;
                                }
                            }
                        }
                    }
                }
                if(tyty == "1"){ // 웹툰 관련
                    QStringList imglist = img.split('_', Qt::SkipEmptyParts); // _웹툰 이름 나누기 위해
                    int imgcount = imglist.size(); // 갯수 확인용
                    if (imgcount != 0){  // 파일 전송
                        QString yyyy;
                        if (ty=="0"){
                            yyyy = "SELECT COUNT(*) FROM webtoon.webtoon where title not like '" + imglist.at(0) + "'";
                            for (int i=1; i<imgcount; i++){
                                yyyy = yyyy + " and title not like '" + imglist.at(i) + "'";
                            }
                            query.prepare(yyyy);
                        }
                        else{
                            yyyy = "SELECT COUNT(*) FROM webtoon.webtoon where release_day = "+ty+" and title not like '" + imglist.at(0) + "'";
                            for (int i=1; i<imgcount; i++){
                                yyyy = yyyy + " and title not like '" + imglist.at(i) + "'";
                            }
                            query.prepare(yyyy);
                        }
                        if (query.exec() && query.next()) {
                            int count = query.value(0).toInt();
                            QString yyyy1;
                            if (count != 0){
                                if (ty=="0"){
                                    yyyy1 = "SELECT thumbnail_url FROM webtoon.webtoon where title not like '" + imglist.at(0) + "'";
                                    for (int i=1; i<imgcount; i++){
                                        yyyy1 = yyyy1 + " and title not like '" + imglist.at(i) + "'";
                                    }
                                    query.prepare(yyyy1);
                                }
                                else{
                                    yyyy1 = "SELECT thumbnail_url FROM webtoon.webtoon WHERE release_day = "+ty+" and title not like '" + imglist.at(0) + "'";
                                    for (int i=1; i<imgcount; i++){
                                        yyyy1 = yyyy1 + " and title not like '" + imglist.at(i) + "'";
                                    }
                                    query.prepare(yyyy1);
                                }
                                int hcount=0;
                                if (query.exec()){
                                    while (query.next() && hcount < count) {
                                        QString imgy = query.value(0).toString();
                                        // 파일 경로 가져오고, 경로 문제시 경고 출력
                                        QString filePath = imgy;
                                        // 전송 할 file 객체를 경로 지정해서 열고
                                        QFile m_file(filePath);
                                        if(m_file.open(QIODevice::ReadOnly))
                                        {
                                            // file 이름을 가져오고
                                            QFileInfo fileInfo(m_file.fileName());
                                            QString fileName(fileInfo.fileName());
                                            // stream으로 보내는데
                                            QDataStream socketStream(clientConnection);
                                            socketStream.setVersion(QDataStream::Qt_5_15);
                                            ui->connMsgEdit->append(fileName);
                                            // 헤더 부분에 fileType을 attachment로 설정한다.
                                            QByteArray header;
                                            header.prepend(QString("fileType:attachment,fileName:%1,fileSize:%2;").arg(fileName).arg(m_file.size()).toUtf8());
                                            header.resize(128);

                                            // QByteArray에 file을 byte로 할당하고
                                            QByteArray byteArray = m_file.readAll();
                                            // header 정보를 앞에 넣어준다.
                                            byteArray.prepend(header);
                                            // stream으로 byteArray 정보 전송
                                            socketStream << byteArray;
                                            ui->connMsgEdit->append(fileName);
                                        }
                                    }
                                    hcount++;
                                }
                            }
                            else{
                                QByteArray header;
                                header.prepend(QString("fileType:message,fileName:,fileSize:0;").toUtf8());
                                // 2. 헤더 크기를 128바이트로 맞춥니다.
                                header.resize(128);
                                // 3. 소켓 스트림으로 헤더를 보냅니다.
                                QDataStream socketStream(clientConnection);
                                socketStream.setVersion(QDataStream::Qt_5_15);
                                socketStream << header;
                            }
                        }
                        else{
                            QByteArray header;
                            header.prepend(QString("fileType:message,fileName:,fileSize:0;").toUtf8());
                            // 2. 헤더 크기를 128바이트로 맞춥니다.
                            header.resize(128);
                            // 3. 소켓 스트림으로 헤더를 보냅니다.
                            QDataStream socketStream(clientConnection);
                            socketStream.setVersion(QDataStream::Qt_5_15);
                            socketStream << header;
                        }
                    }
                    else{
                        QByteArray header;
                        header.prepend(QString("fileType:message,fileName:,fileSize:0;").toUtf8());
                        // 2. 헤더 크기를 128바이트로 맞춥니다.
                        header.resize(128);
                        // 3. 소켓 스트림으로 헤더를 보냅니다.
                        QDataStream socketStream(clientConnection);
                        socketStream.setVersion(QDataStream::Qt_5_15);
                        socketStream << header;
                    }
                }
                if(tyty == "2"){ // 웹툰 갯수
                    query.prepare("SELECT webtoon_id FROM webtoon.webtoon WHERE title = :yout");
                    query.bindValue(":yout", img);
                    if (query.exec() && query.next()) {
                        QString webtoonid = query.value(0).toString();
                        query.prepare("SELECT COUNT(DISTINCT episode_number) FROM webtoon.episode WHERE webtoon_id = :yout");
                        query.bindValue(":yout", webtoonid);
                        if (query.exec() && query.next()) {
                            QString webtooncount = query.value(0).toString();
                            QByteArray responseData = webtooncount.toUtf8();
                            clientConnection->write(responseData);
                        }
                    }
                }
                if(tyty == "3"){ // 웝툰화
                    QString foundId = query.value(0).toString();
                    query.prepare("SELECT webtoon_id FROM webtoon.webtoon WHERE title = :yout");
                    query.bindValue(":yout", img);
                    if (query.exec() && query.next()) {
                        QString webtoonid = query.value(0).toString();
                        query.prepare("SELECT COUNT(*) FROM webtoon.episode WHERE webtoon_id = :yout and episode_number = :number");
                        query.bindValue(":yout", webtoonid);
                        query.bindValue(":number", ty);
                        if (query.exec() && query.next()) {
                            int webtooncount = query.value(0).toInt();
                            query.prepare("SELECT content_url FROM webtoon.episode WHERE webtoon_id = :yout and episode_number = :number");
                            query.bindValue(":yout", webtoonid);
                            query.bindValue(":number", ty);
                            int hcount=0;
                            if (query.exec()){
                                while (query.next() && hcount < webtooncount) {
                                    QString imgy = query.value(0).toString();
                                    // 파일 경로 가져오고, 경로 문제시 경고 출력
                                    QString filePath = imgy;
                                    // 전송 할 file 객체를 경로 지정해서 열고
                                    QFile m_file(filePath);
                                    if(m_file.open(QIODevice::ReadOnly))
                                    {
                                        QString hhcount = QString::number(hcount);
                                        // file 이름을 가져오고
                                        QFileInfo fileInfo(m_file.fileName());
                                        QString fileName(fileInfo.fileName());
                                        // stream으로 보내는데
                                        QDataStream socketStream(clientConnection);
                                        socketStream.setVersion(QDataStream::Qt_5_15);
                                        // 헤더 부분에 fileType을 attachment로 설정한다.
                                        QByteArray header;
                                        header.prepend(QString("fileType:attachment,fileName:%1,fileSize:%2,hhcount:%3;").arg(fileName).arg(m_file.size()).arg(hhcount).toUtf8());
                                        header.resize(128);

                                        // QByteArray에 file을 byte로 할당하고
                                        QByteArray byteArray = m_file.readAll();
                                        // header 정보를 앞에 넣어준다.
                                        byteArray.prepend(header);
                                        // stream으로 byteArray 정보 전송
                                        socketStream << byteArray;
                                    }
                                }
                                hcount++;
                                QSqlQuery qquery(db);
                                qquery.prepare("SELECT user_cache FROM webtoon.cache WHERE member_id = :mid");
                                qquery.bindValue(":mid", foundId);
                                if (qquery.exec() && qquery.next()) {
                                    int fo = qquery.value(0).toInt();
                                    fo = fo-200;
                                    QString found = QString::number(fo);
                                    qquery.prepare("UPDATE cache SET user_cache = :cache WHERE member_id  = :mid");
                                    qquery.bindValue(":cache", found);
                                    qquery.bindValue(":mid", foundId);
                                    if (qquery.exec()){
                                        QSqlQuery qqquery(db);
                                        qqquery.prepare("INSERT INTO `webtoon`.`archive` (`member_id`, `webtoon_id`, `episode_id`, `mycache`) VALUES ('"+foundId+"', '"+img+"', '"+ty+"화', '"+found+"');");
                                        if (qqquery.exec()){
                                            responseMessage = found;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                if(tyty == "4"){ // 결제 화면
                    QString mid = query.value(0).toString();
                    query.prepare("SELECT user_cache FROM webtoon.cache WHERE member_id = :mid");
                    query.bindValue(":mid",mid);
                    if (query.exec() && query.next()) {
                        QString mycache = query.value(0).toString();
                        QByteArray responseData = mycache.toUtf8();
                        clientConnection->write(responseData);
                    }
                }
                if(tyty == "5"){ // 웝툰화
                    QString mid = query.value(0).toString();
                    query.prepare("SELECT webtoon_id FROM webtoon.webtoon WHERE title = :yout");
                    query.bindValue(":yout", img);
                    QStringList imglist = mimg.split('_', Qt::SkipEmptyParts); // _웹툰 이름 나누기 위해
                    int imgcount = imglist.size(); // 갯수 확인용
                    if (imgcount !=0){
                        QString yyyy;
                        if (query.exec() && query.next()) {
                            QString webtoonid = query.value(0).toString();
                            yyyy = "SELECT COUNT(*) FROM webtoon.episode where webtoon_id = "+webtoonid+" and episode_number = "+ty;
                            for (int i=0; i<imgcount; i++){
                                yyyy = yyyy + " and title not like '" + imglist.at(i) + "'";
                            }
                            query.prepare(yyyy);
                            if (query.exec() && query.next()) {
                                int webtooncount = query.value(0).toInt();
                                QString yyyy1;
                                if (webtooncount != 0){
                                    yyyy1 = "SELECT content_url FROM webtoon.episode where webtoon_id = "+webtoonid+" and episode_number = "+ty;
                                    for (int i=0; i<imgcount; i++){
                                        yyyy1 = yyyy1 + " and title not like '" + imglist.at(i) + "'";
                                    }
                                    query.prepare(yyyy1);
                                    int hcount=0;
                                    if (query.exec()){
                                        while (query.next() && hcount < webtooncount) {
                                            QString imgy = query.value(0).toString();
                                            // 파일 경로 가져오고, 경로 문제시 경고 출력
                                            QString filePath = imgy;
                                            // 전송 할 file 객체를 경로 지정해서 열고
                                            QFile m_file(filePath);
                                            if(m_file.open(QIODevice::ReadOnly))
                                            {
                                                QString hhcount = QString::number(hcount);
                                                // file 이름을 가져오고
                                                QFileInfo fileInfo(m_file.fileName());
                                                QString fileName(fileInfo.fileName());
                                                // stream으로 보내는데
                                                QDataStream socketStream(clientConnection);
                                                socketStream.setVersion(QDataStream::Qt_5_15);
                                                // 헤더 부분에 fileType을 attachment로 설정한다.
                                                QByteArray header;
                                                header.prepend(QString("fileType:attachment,fileName:%1,fileSize:%2,hhcount:%3;").arg(fileName).arg(m_file.size()).arg(hhcount).toUtf8());
                                                header.resize(128);

                                                // QByteArray에 file을 byte로 할당하고
                                                QByteArray byteArray = m_file.readAll();
                                                // header 정보를 앞에 넣어준다.
                                                byteArray.prepend(header);
                                                // stream으로 byteArray 정보 전송
                                                socketStream << byteArray;
                                            }
                                        }
                                        hcount++;
                                    }
                                }
                                else{
                                    QByteArray header;
                                    header.prepend(QString("fileType:message,fileName:,fileSize:0;").toUtf8());
                                    // 2. 헤더 크기를 128바이트로 맞춥니다.
                                    header.resize(128);
                                    // 3. 소켓 스트림으로 헤더를 보냅니다.
                                    QDataStream socketStream(clientConnection);
                                    socketStream.setVersion(QDataStream::Qt_5_15);
                                    socketStream << header;
                                }
                            }
                            else{
                                QByteArray header;
                                header.prepend(QString("fileType:message,fileName:,fileSize:0;").toUtf8());
                                // 2. 헤더 크기를 128바이트로 맞춥니다.
                                header.resize(128);
                                // 3. 소켓 스트림으로 헤더를 보냅니다.
                                QDataStream socketStream(clientConnection);
                                socketStream.setVersion(QDataStream::Qt_5_15);
                                socketStream << header;
                            }
                        }
                        else{
                            QByteArray header;
                            header.prepend(QString("fileType:message,fileName:,fileSize:0;").toUtf8());
                            // 2. 헤더 크기를 128바이트로 맞춥니다.
                            header.resize(128);
                            // 3. 소켓 스트림으로 헤더를 보냅니다.
                            QDataStream socketStream(clientConnection);
                            socketStream.setVersion(QDataStream::Qt_5_15);
                            socketStream << header;
                        }
                    }
                    else{
                        QByteArray header;
                        header.prepend(QString("fileType:message,fileName:,fileSize:0;").toUtf8());
                        // 2. 헤더 크기를 128바이트로 맞춥니다.
                        header.resize(128);
                        // 3. 소켓 스트림으로 헤더를 보냅니다.
                        QDataStream socketStream(clientConnection);
                        socketStream.setVersion(QDataStream::Qt_5_15);
                        socketStream << header;
                    }
                }
                if(tyty == "6"){ // 즐겨찾기 정보 보내기
                    if (ty == "0"){
                        QString mid = query.value(0).toString();
                        query.prepare("SELECT webtoon_id FROM webtoon.webtoon WHERE title = :yout");
                        query.bindValue(":yout", img);
                        if (query.exec() && query.next()) {
                            QString wid = query.value(0).toString();
                            query.prepare("SELECT count(*) FROM webtoon.star WHERE member_id = :mid and webtoon_id = :wid");
                            query.bindValue(":mid", mid);
                            query.bindValue(":wid", wid);
                            if (query.exec() && query.next()) {
                                QString yn = query.value(0).toString();
                                if (yn=="1"){
                                    responseMessage = "즐겨찾기:yes";
                                    QByteArray responseData = responseMessage.toUtf8();
                                    clientConnection->write(responseData);
                                }else{
                                    responseMessage = "즐겨찾기:no";
                                    QByteArray responseData = responseMessage.toUtf8();
                                    clientConnection->write(responseData);
                                }
                            }
                            else{
                                responseMessage = "오류";
                                QByteArray responseData = responseMessage.toUtf8();
                                clientConnection->write(responseData);
                            }
                        }
                    }
                    if (ty == "1"){
                        QString mid = query.value(0).toString();
                        query.prepare("SELECT webtoon_id FROM webtoon.webtoon WHERE title = :yout");
                        query.bindValue(":yout", img);
                        if (query.exec() && query.next()) {
                            QString wid = query.value(0).toString();
                            query.prepare("SELECT count(*) FROM webtoon.star WHERE member_id = :mid and webtoon_id = :wid");
                            query.bindValue(":mid", mid);
                            query.bindValue(":wid", wid);
                            ui->connMsgEdit->append("여기");
                            if (query.exec() && query.next()) {
                                QString yn = query.value(0).toString();
                                if (yn=="1"){
                                    ui->connMsgEdit->append("여기");
                                    query.prepare("SELECT id FROM webtoon.star WHERE member_id = :mid and webtoon_id = :wid");
                                    query.bindValue(":mid", mid);
                                    query.bindValue(":wid", wid);
                                    if (query.exec() && query.next()) {
                                        ui->connMsgEdit->append("여기");
                                        QString youid = query.value(0).toString();
                                        query.prepare("DELETE FROM `webtoon`.`star` WHERE (`id` = '"+youid+"');");
                                        if (query.exec()) {
                                            ui->connMsgEdit->append("여기");
                                            responseMessage = "즐겨찾기:no";
                                            QByteArray responseData = responseMessage.toUtf8();
                                            clientConnection->write(responseData);
                                        }
                                    }
                                }
                                else{
                                    ui->connMsgEdit->append("여기");
                                    query.prepare("INSERT INTO webtoon.star (member_id, webtoon_id) VALUES (:mid,:wid)");
                                    query.bindValue(":wid", wid);
                                    query.bindValue(":mid", mid);
                                    if (query.exec()) {
                                        responseMessage = "즐겨찾기:yes";
                                        QByteArray responseData = responseMessage.toUtf8();
                                        clientConnection->write(responseData);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            else{
                responseMessage = "8";
            }
        }
        break;
    }
    case 5: { // 보관함
        QJsonDocument doc = QJsonDocument::fromJson(content.toUtf8());
        if (!doc.isNull() && doc.isObject()) {
            QJsonObject obj = doc.object();
            QString id = obj.value("id").toString();
            QString pw = obj.value("pw").toString();
            QSqlQuery query(db);
            query.prepare("SELECT member_id FROM webtoon.member WHERE user_id = :user_id AND password = SHA2(:password, 256)");
            query.bindValue(":user_id", id);
            query.bindValue(":password", pw);
            if (query.exec() && query.next()) {
                QString foundId = query.value(0).toString();
                query.prepare("SELECT COUNT(*) FROM webtoon.star WHERE member_id = :mid");
                query.bindValue(":mid", foundId);
                if (query.exec() && query.next()) {
                    int count = query.value(0).toInt();
                    QString my1="";
                    QString my;
                    query.prepare("SELECT webtoon_id FROM webtoon.star WHERE member_id = :mid");
                    query.bindValue(":mid", foundId);
                    if (query.exec() && query.next()) {
                        for (int i=0; i<count; i++){
                            my = query.value(0).toString();
                            QSqlQuery query1(db);
                            ui->connMsgEdit->append(my);
                            query1.prepare("SELECT title FROM webtoon.webtoon WHERE webtoon_id = :my");
                            query1.bindValue(":my", my);
                            if (query1.exec() && query1.next()) {
                                my1=my1+query1.value(0).toString()+'\n';
                                ui->connMsgEdit->append(my1);
                            }
                            query.next();
                        }
                        responseMessage = my1;
                        ui->connMsgEdit->append(my1);
                    }
                }
            }
        }
        break;
    }
    case 6: { // 캐시내역
        QJsonDocument doc = QJsonDocument::fromJson(content.toUtf8());
        if (!doc.isNull() && doc.isObject()) {
            QJsonObject obj = doc.object();
            QString id = obj.value("id").toString();
            QString pw = obj.value("pw").toString();
            QString ty = obj.value("ty").toString();
            if (ty=="0"){
                QSqlQuery query(db);
                query.prepare("SELECT member_id FROM webtoon.member WHERE user_id = :user_id AND password = SHA2(:password, 256)");
                query.bindValue(":user_id", id);
                query.bindValue(":password", pw);
                if (query.exec() && query.next()) {
                    QString foundId = query.value(0).toString();
                    query.prepare("SELECT user_cache FROM webtoon.cache WHERE member_id = :mid");
                    query.bindValue(":mid", foundId);
                    ui->connMsgEdit->append(foundId);
                    if (query.exec() && query.next()) {
                        ui->connMsgEdit->append(foundId);
                        QString cache = query.value(0).toString();
                        responseMessage = cache+"원";
                    }
                }
            }
            if (ty=="1"){
                QSqlQuery query(db);
                query.prepare("SELECT member_id FROM webtoon.member WHERE user_id = :user_id AND password = SHA2(:password, 256)");
                query.bindValue(":user_id", id);
                query.bindValue(":password", pw);
                if (query.exec() && query.next()) {
                    QString foundId = query.value(0).toString();
                    query.prepare("SELECT webtoon_id, episode_id, mycache FROM webtoon.archive WHERE member_id = :mid");
                    query.bindValue(":mid", foundId);
                    if (query.exec()) {
                        while (query.next()) {
                            QString webtoonId = query.value(0).isNull() ? "캐시" : query.value(0).toString();
                            QString episodeId = query.value(0).isNull() ? "충전함" : query.value(1).toString();
                            QString mycache   = query.value(2).toString();
                            responseMessage = QString("%1 %2 %3\n").arg(webtoonId, episodeId, mycache) + responseMessage;
                        }
                    }
                }
            }
        } else {
            responseMessage = "실패";
        }
        break;
    }
    case 7: { // 캐시충전
        QJsonDocument doc = QJsonDocument::fromJson(content.toUtf8());
        if (!doc.isNull() && doc.isObject()) {
            QJsonObject obj = doc.object();
            QString id = obj.value("id").toString();
            QString pw = obj.value("pw").toString();
            QString cache = obj.value("cache").toString();

            QSqlQuery query(db);
            query.prepare("SELECT member_id FROM webtoon.member WHERE user_id = :user_id AND password = SHA2(:password, 256)");
            query.bindValue(":user_id", id);
            query.bindValue(":password", pw);
            if (query.exec() && query.next()) {
                QString foundId = "";
                foundId = query.value(0).toString();
                query.prepare("SELECT user_cache FROM webtoon.cache WHERE member_id = :mid");
                query.bindValue(":mid", foundId);
                if (query.exec() && query.next()) {
                    int fo;
                    fo = query.value(0).toInt();
                    fo = fo+cache.toInt();
                    QString found = QString::number(fo);
                    query.prepare("UPDATE cache SET user_cache = :cache WHERE member_id  = :mid");
                    query.bindValue(":cache", found);
                    query.bindValue(":mid", foundId);
                    if (query.exec()){
                        QSqlQuery qquery(db);
                        qquery.prepare("INSERT INTO `webtoon`.`archive` (`member_id`, `mycache`) VALUES ('"+foundId+"', '"+found+"');");
                        if (qquery.exec()){
                            responseMessage = found;
                        }
                        else{
                            responseMessage = "실패";
                        }
                    }
                    else{
                        responseMessage = "실패";
                    }
                }
            }
        }
        break;
    }
    case 8: { // 내 정보 설정
        QJsonDocument doc = QJsonDocument::fromJson(content.toUtf8());
        if (!doc.isNull() && doc.isObject()) {
            QJsonObject obj = doc.object();
            QString ty = obj.value("ty").toString();
            QString id = obj.value("id").toString();
            QString pw = obj.value("pw").toString();
            QString nick = obj.value("nick").toString();
            QSqlQuery query(db);
            if (ty == "0"){
                QString yyyy="SELECT nickname FROM member WHERE user_id = '"+id+"' AND password = SHA2('"+pw+"', 256)";
                query.prepare(yyyy);
                if (query.exec()&& query.next()) {
                    QString foundnick = query.value(0).toString();
                    responseMessage = foundnick;
                }
                else{
                    responseMessage = "8";
                }
            }
            if (ty == "1"){
                query.prepare("SELECT member_id FROM webtoon.member WHERE user_id = :user_id AND password = SHA2(:password, 256)");
                query.bindValue(":user_id", id);
                query.bindValue(":password", pw);
                if (query.exec() && query.next()) {
                    QString foundnick = query.value(0).toString();
                    query.prepare("UPDATE member SET nickname = :nick WHERE member_id = :mid");
                    query.bindValue(":mid", foundnick);
                    query.bindValue(":nick", nick);
                    if (query.exec()) {
                        responseMessage = "성공적으로 바뀌었 습니다";
                    }
                    else{
                        responseMessage = "8";
                    }
                }
                else{
                    responseMessage = "8";
                }
            }
        } else {
            responseMessage = "8";
        }
        break;
    }
    case 9: { // 내 정보 설정
        QJsonDocument doc = QJsonDocument::fromJson(content.toUtf8());
        if (!doc.isNull() && doc.isObject()) {
            QJsonObject obj = doc.object();
            QString id = obj.value("id").toString();
            QString pw = obj.value("pw").toString();
            QSqlQuery query(db);
            query.prepare("SELECT member_id FROM webtoon.member WHERE user_id = :user_id AND password = SHA2(:password, 256)");
            query.bindValue(":user_id", id);
            query.bindValue(":password", pw);
            if (query.exec() && query.next()) {
                QString foundnick = query.value(0).toString();
                ui->connMsgEdit->append(foundnick);
                query.prepare("UPDATE `webtoon`.`member` SET `yes` = '1' WHERE (`member_id` = '"+foundnick+"');");
                if (query.exec()) {
                    responseMessage = "yes";
                }
            }
        }
        break;
    }
    default:
        responseMessage = "타입 실패";
        break;
    }

    // 응답 전송 및 연결 종료
    if (requestType.toInt()!=4){
        QByteArray responseData = responseMessage.toUtf8();
        clientConnection->write(responseData);
    }
    clientConnection->disconnectFromHost();
}

Widget::~Widget()
{
    if (tcpServer) { tcpServer->close(); tcpServer->deleteLater(); }
    if (db.isOpen()) db.close();
    delete ui;
}

