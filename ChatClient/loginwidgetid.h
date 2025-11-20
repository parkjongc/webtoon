#ifndef LOGINWIDGETID_H
#define LOGINWIDGETID_H

#include <QWidget>
#include <QTcpSocket>

namespace Ui {
class loginwiget_id;
}

class loginwiget_id : public QWidget
{
    Q_OBJECT

public:
    explicit loginwiget_id(QWidget *parent = nullptr);
    ~loginwiget_id();

private:
    Ui::loginwiget_id *ui;
    QTcpSocket *socket;

private slots:
    void joinBtnClicked();
    void SocketConnected();
    void readMessage();

signals:
    void backBtnClicked();
};

#endif // LOGINWIDGETID_H
