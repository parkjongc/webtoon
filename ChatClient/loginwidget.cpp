#include "loginwidget.h"
#include "ui_loginwidget.h"
#include <QTimer>

LoginWidget::LoginWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LoginWidget)
{
    ui->setupUi(this);
    this->setWindowTitle("kakarot");

    connect(ui->loginButton, &QPushButton::clicked,
            this, &LoginWidget::loginBtnClicked);
    connect(ui->idButton, &QPushButton::clicked,
            this, &LoginWidget::idBtnClicked);
    connect(ui->pwButton, &QPushButton::clicked,
            this, &LoginWidget::pwBtnClicked);
    connect(ui->joinButton, &QPushButton::clicked,
            this, &LoginWidget::joinBtnClicked);
}

void LoginWidget::loginBtnClicked()
{
    QString serverIp = "10.10.21.117";
    QString id = ui->idLineEdit->text().trimmed();
    QString pw = ui->passLineEdit->text().trimmed();
    emit sig_loginInfo(serverIp, id, pw);
    QTimer::singleShot(500, this, [=]() {
        // 이 부분이 1초 뒤에 실행됩니다.
        ui->loginlabel->setText("로그인 실패");
    });
}


void LoginWidget::idBtnClicked()
{
    ui->loginlabel->setText("");
    this->hide();
    loginWidgetid = new loginwiget_id;
    loginWidgetid->move(this->pos().x(),this->pos().y());
    loginWidgetid->show();
    connect(loginWidgetid, &loginwiget_id::backBtnClicked,
            this,        &LoginWidget::didBtnClicked);
}
void LoginWidget::didBtnClicked(){
    loginWidgetid->hide();
    this->move(loginWidgetid->pos().x(),loginWidgetid->pos().y());
    delete loginWidgetid;
    this->show();
}

void LoginWidget::pwBtnClicked()
{
    ui->loginlabel->setText("");
    this->hide();
    loginWidgetpw = new loginwiget_pw;
    loginWidgetpw->move(this->pos().x(),this->pos().y());
    loginWidgetpw->show();
    connect(loginWidgetpw, &loginwiget_pw::backBtnClicked,
            this,        &LoginWidget::dpwBtnClicked);
}
void LoginWidget::dpwBtnClicked(){
    loginWidgetpw->hide();
    this->move(loginWidgetpw->pos().x(),loginWidgetpw->pos().y());
    delete loginWidgetpw;
    this->show();
}

void LoginWidget::joinBtnClicked()
{
    ui->loginlabel->setText("");
    this->hide();
    loginWidgeth = new loginwidget_h();
    loginWidgeth->move(this->pos().x(),this->pos().y());
    loginWidgeth->show();
    connect(loginWidgeth, &loginwidget_h::backBtnClicked,
            this,        &LoginWidget::djoinBtnClicked);
}
void LoginWidget::djoinBtnClicked()
{
    loginWidgeth->hide();
    this->move(loginWidgeth->pos().x(),loginWidgeth->pos().y());
    delete loginWidgeth;
    this->show();
}


LoginWidget::~LoginWidget()
{
    delete ui;
}
