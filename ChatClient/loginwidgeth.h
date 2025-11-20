#ifndef LOGINWIDGETH_H
#define LOGINWIDGETH_H

#include <QWidget>
#include <QTcpSocket>

namespace Ui {
class loginwidget_h;
}

class loginwidget_h : public QWidget
{
    Q_OBJECT

public:
    explicit loginwidget_h(QWidget *parent = nullptr);
    ~loginwidget_h();

private:
    Ui::loginwidget_h *ui;
    QTcpSocket *socket;

private slots:
    void joinBtnClicked();
    void SocketConnected();
    void readMessage();

signals:
    void backBtnClicked();
};

#endif // LOGINWIDGETH_H
