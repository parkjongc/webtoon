#include "my.h"
#include "ui_my.h"
#include <QJsonObject>
#include <QJsonDocument>

my::my(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::my)
{
    ui->setupUi(this);
    this->setWindowTitle("kakarot");

    connect(ui->homeButton, &QPushButton::clicked,
            this, &my::homeBtnClicked);
    connect(ui->boxButton, &QPushButton::clicked,
            this, &my::boxBtnClicked);

    connect(ui->cacheButton, &QPushButton::clicked,
            this, &my::cacheBtnClicked);
    connect(ui->chargeButton, &QPushButton::clicked,
            this, &my::chargeBtnClicked);
    connect(ui->inforButton, &QPushButton::clicked,
            this, &my::inforBtnClicked);
}

void my::cacheBtnClicked(){
    this->hide();
    cache1 = new cache;
    cache1->move(this->pos().x(),this->pos().y());
    cache1->id=id;
    cache1->pw=pw;
    cache1->setup();
    cache1->show();
    connect(cache1, &cache::backBtnClicked,
            this,        &my::dcachebt);
}
void my::dcachebt(){
    cache1->hide();
    this->move(cache1->pos().x(),cache1->pos().y());
    delete cache1;
    this->show();
}

void my::chargeBtnClicked(){
    charge1 = new charge;
    charge1->move(this->pos().x(),this->pos().y());
    charge1->id = id;
    charge1->pw = pw;
    charge1->show();
    this->hide();
    connect(charge1, &charge::backBtnClicked,
            this,        &my::dchargebt);
}
void my::dchargebt(){
    this->move(charge1->pos().x(),charge1->pos().y());
    this->show();
    charge1->hide();
    delete charge1;
}

void my::inforBtnClicked(){
    infor1 = new information;
    infor1->move(this->pos().x(),this->pos().y());
    infor1->id = id;
    infor1->pw = pw;
    infor1->setup();
    infor1->show();
    this->hide();
    connect(infor1, &information::backBtnClicked,
            this,        &my::dinforbt);
    connect(infor1, &information::bbackBtnClicked,
            this,        &my::ddinforbt);
}
void my::dinforbt(){
    this->move(infor1->pos().x(),infor1->pos().y());
    this->show();
    infor1->hide();
    delete infor1;
}
void my::ddinforbt(){
    this->move(infor1->pos().x(),infor1->pos().y());
    this->show();
    infor1->hide();
    delete infor1;
    dhomeBtnClicked();
}

my::~my()
{
    delete ui;
}
