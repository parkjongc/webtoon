#ifndef INFORMATION_H
#define INFORMATION_H

#include <QWidget>
#include "removemove.h"
#include <QTcpSocket>

namespace Ui {
class information;
}

class information : public QWidget
{
    Q_OBJECT

public:
    explicit information(QWidget *parent = nullptr);
    ~information();
    QString nick;
    QString id;
    QString pw;
    void setup();

private:
    Ui::information *ui;
    removemove *removemove1;
    QTcpSocket *socket;
    QString ty;

private slots:
    void removebt();
    void dremovemovebt();
    void ddremovemovebt();
    void joinBtnClicked();
    void SocketConnected();
    void readMessage();

signals:
    void backBtnClicked();
    void bbackBtnClicked();
};

#endif // INFORMATION_H
