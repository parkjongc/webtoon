#ifndef MY_H
#define MY_H

#include <QWidget>
#include "cache.h"
#include "charge.h"
#include "information.h"
#include <QTcpSocket>

namespace Ui {
class my;
}

class my : public QWidget
{
    Q_OBJECT

public:
    explicit my(QWidget *parent = nullptr);
    ~my();
    QString    id;
    QString    pw;

private:
    Ui::my *ui;
    cache *cache1;
    charge *charge1;
    information *infor1;

private slots:
    void cacheBtnClicked();
    void chargeBtnClicked();
    void inforBtnClicked();
    void dcachebt();
    void dchargebt();
    void dinforbt();
    void ddinforbt();

signals:
    void homeBtnClicked();
    void boxBtnClicked();
    void dhomeBtnClicked();

};

#endif // MY_H
