#ifndef CACHE_H
#define CACHE_H

#include <QWidget>
#include <QTcpSocket>

namespace Ui {
class cache;
}

class cache : public QWidget
{
    Q_OBJECT

public:
    explicit cache(QWidget *parent = nullptr);
    ~cache();
    QString id;
    QString pw;
    void setup();

private:
    Ui::cache *ui;
    QTcpSocket *socket;
    void SocketConnected();
    void readMessage();
    QTcpSocket *socket1;
    void Socket1Connected();
    void read1Message();

signals:
    void backBtnClicked();
};

#endif // CACHE_H
