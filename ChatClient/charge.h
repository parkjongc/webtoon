#ifndef CHARGE_H
#define CHARGE_H

#include <QWidget>
#include <QTcpSocket>

namespace Ui {
class charge;
}

class charge : public QWidget
{
    Q_OBJECT

public:
    explicit charge(QWidget *parent = nullptr);
    ~charge();
    QString    id;
    QString    pw;

private:
    Ui::charge *ui;
    QTcpSocket *socket;
    QString cache;

private slots:
    void BtnClicked10man();
    void BtnClicked5man();
    void BtnClicked1man();
    void BtnClicked5chan();
    void BtnClicked1chan();
    void joinBtnClicked();
    void SocketConnected();
    void readMessage();

signals:
    void backBtnClicked();
};

#endif // CHARGE_H
