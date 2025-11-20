#ifndef HOME_H
#define HOME_H

#include <QWidget>
#include <QTcpSocket>
#include "loginwidget.h"
#include "box.h"
#include "my.h"
#include "wlist.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QRegularExpressionMatch>
#include <QFile> // 파일 처리를 위해 추가
#include <QFileInfo> // 파일 정보 처리를 위해 추가
#include <QLabel>
#include <QPushButton>


QT_BEGIN_NAMESPACE
namespace Ui { class home; }
QT_END_NAMESPACE
class home : public QWidget
{
    Q_OBJECT
private :
    Ui::home *ui;
    LoginWidget *loginWidget;
    box *box1;
    my *my1;
    wlist *wlist1;
    QTcpSocket *socket3;
    QTcpSocket *socket2;
    QTcpSocket *socket1;
    QTcpSocket *socket;
    QString    ipAddr;
    QString    userid;
    QString    userpw;
    int count;
    int a,b,c=1,i;
    QString    ty = "0";
    QString img;
    QString pg;
    QVector<QPushButton*> mybuttons;
    QVector<QLabel*> mylaber;

private slots:
    void loginInfo(QString addr, QString id, QString pw);
    void bt1();
    void bt2();
    void bt3();
    void bt4();
    void bt5();
    void bt6();
    void bt7();
    void bt8();
    void boxbt();
    void mybt();
    void dboxbt();
    void dmybt();
    void ddmybt();
    void dboxmybt();
    void dmyboxbt();
    void readMessage();
    void SocketConnected();
    void read1Message();
    void Socket1Connected();
    void read2Message();
    void Socket2Connected();
    void soketcon();
    void soketcon1();
    void fremove();
    void cbt(QString imagePath,QString imgname);
    void read3Message();
    void Socket3Connected();
    void soketcon2();
    void dwlistBtnClicked();

public:
    explicit home(QWidget *parent = nullptr);
    ~home();
    QString    id;
    QString    pw;
};

#endif // HOME_H
