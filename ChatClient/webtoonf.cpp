#include "webtoonf.h"
#include "ui_webtoonf.h"

webtoonf::webtoonf(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::webtoonf)
{
    ui->setupUi(this);
    connect(ui->backButton, &QPushButton::clicked,
            this, &webtoonf::backBtnClicked);
    ui->scrollArea->setWidgetResizable(true);
}
void webtoonf::imgme(QString img, int count){
    cbt(img,count);
}
void webtoonf::cbt(QString imagePath,int imgnum){
    QLabel *laber = new QLabel(ui->scrollAreaWidgetContents);
    QPixmap pixmap(imagePath);
    mylaber.append(laber);
    laber->setPixmap(pixmap);
    QPixmap scaledPixmap = QPixmap(imagePath).scaled(320, 9999, Qt::KeepAspectRatio);
    laber->setPixmap(scaledPixmap); laber->setFixedSize(scaledPixmap.size());
    laber->setAlignment(Qt::AlignHCenter);
    QLayout *layout = ui->scrollAreaWidgetContents->layout();
    if (layout) {
        layout->addWidget(laber);
    }
    laber->show();
}

webtoonf::~webtoonf()
{
    delete ui;
}
