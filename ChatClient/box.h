#ifndef BOX_H
#define BOX_H

#include <QWidget>
#include <QTcpSocket>

namespace Ui {
class box;
}

class box : public QWidget
{
    Q_OBJECT

public:
    explicit box(QWidget *parent = nullptr);
    ~box();
    void BtnClicked();
    QString id;
    QString pw;

private:
    Ui::box *ui;
    QTcpSocket *socket;

private slots:
    void newBtnClicked();
    void starBtnClicked();
    void SocketConnected();
    void readMessage();

signals:
    void homeBtnClicked();
    void myBtnClicked();
};

#endif // BOX_H
