#ifndef LOGINWIDGETPW_H
#define LOGINWIDGETPW_H

#include <QWidget>
#include <QTcpSocket>

namespace Ui {
class loginwiget_pw;
}

class loginwiget_pw : public QWidget
{
    Q_OBJECT

public:
    explicit loginwiget_pw(QWidget *parent = nullptr);
    ~loginwiget_pw();

private:
    Ui::loginwiget_pw *ui;
    QTcpSocket *socket;

private slots:
    void joinBtnClicked();
    void SocketConnected();
    void readMessage();

signals:
    void backBtnClicked();
};

#endif // LOGINWIDGETPW_H
