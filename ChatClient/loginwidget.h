#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>
#include "loginwidgeth.h"
#include "loginwidgetid.h"
#include "loginwidgetpw.h"

namespace Ui {
class LoginWidget;
}

class LoginWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoginWidget(QWidget *parent = nullptr);
    ~LoginWidget();

private:
    Ui::LoginWidget *ui;
    loginwidget_h *loginWidgeth;
    loginwiget_id *loginWidgetid;
    loginwiget_pw *loginWidgetpw;

private slots:
    void loginBtnClicked();
    void idBtnClicked();
    void pwBtnClicked();
    void joinBtnClicked();
    void didBtnClicked();
    void dpwBtnClicked();
    void djoinBtnClicked();

signals:
    void sig_loginInfo(QString addr, QString id, QString pw);

};

#endif // LOGINWIDGET_H
