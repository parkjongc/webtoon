#ifndef WEBTOONF_H
#define WEBTOONF_H

#include <QWidget>
#include <QLabel>

namespace Ui {
class webtoonf;
}

class webtoonf : public QWidget
{
    Q_OBJECT

public:
    explicit webtoonf(QWidget *parent = nullptr);
    ~webtoonf();

public:
    void imgme(QString img, int count);

private slots:
    void cbt(QString imagePath,int imgnum);

private:
    Ui::webtoonf *ui;
    QVector<QLabel*> mylaber;

signals:
    void backBtnClicked();
};

#endif // WEBTOONF_H
