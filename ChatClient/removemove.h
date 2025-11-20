#ifndef REMOVEMOVE_H
#define REMOVEMOVE_H

#include <QWidget>
#include <QTcpSocket>
namespace Ui {
class removemove;
}

class removemove : public QWidget
{
    Q_OBJECT

public:
    explicit removemove(QWidget *parent = nullptr);
    ~removemove();
    QString id;
    QString pw;

private:
    Ui::removemove *ui;
    QTcpSocket *socket;
    void rremoveBtnClicked();
    void rrremoveBtnClicked();
    void readMessage();
    void SocketConnected();

signals:
    void backBtnClicked();
    void removeBtnClicked();
};

#endif // REMOVEMOVE_H
