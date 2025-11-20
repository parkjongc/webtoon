#ifndef WEBTOON_H
#define WEBTOON_H

#include <QWidget>
#include <QTcpSocket>
#include <QJsonDocument>
#include <QJsonObject>

namespace Ui {
class webtoon;
}

class webtoon : public QWidget
{
    Q_OBJECT

public:
    explicit webtoon(QWidget *parent = nullptr);
    ~webtoon();
    QTcpSocket *socket;
    QString    userid;
    QString    userpw;

public slots:
    void setup();

private slots:
    void readMessage();
    void SocketConnected();
    void yes1();
    void no1();

signals:
    void yes();
    void no();

private:
    Ui::webtoon *ui;
    QString responseText;
};

#endif // WEBTOON_H
