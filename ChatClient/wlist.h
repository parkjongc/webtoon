#ifndef WLIST_H
#define WLIST_H

#include <QWidget>
#include <QPushButton>
#include <QTcpSocket>
#include <QJsonDocument>
#include <QJsonObject>
#include <QFile> // 파일 처리를 위해 추가
#include <QFileInfo> // 파일 정보 처리를 위해 추가
#include "webtoon.h"
#include "webtoonf.h"
#include <QScrollBar>

namespace Ui {
class wlist;
}

class wlist : public QWidget
{
    Q_OBJECT

public:
    explicit wlist(QWidget *parent = nullptr);
    ~wlist();
    int    btcount;
    QString    userid;
    QString    userpw;
    QString img;
    QString mimg;

public slots:
    void setup();

private slots:
    void readMessage();
    void SocketConnected();
    void soketcon();
    void read1Message();
    void Socket1Connected();
    void Socket2Connected();
    void read2Message();
    void joinBtnClicked();
    void soketcon1();
    void soketcon2();
    void yes();
    void no();
    void dBtnClicked();

private:
    Ui::wlist *ui;
    QVector<QPushButton*> wlistbutooons;
    webtoon *webtoon1;
    webtoonf *webtoonf1;
    QTcpSocket *socket;
    QTcpSocket *socket1;
    QTcpSocket *socket2;
    int a=15,b=10,i,c=1,d=1;
    QString e,ty;

signals:
    void imgyou(QString img1,int count1);
    void backBtnClicked();
};

#endif // WLIST_H
