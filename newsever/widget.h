#ifndef WIDGET_H
#define WIDGET_H

#include <QObject>
#include <QWidget>
#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QSqlError>
#include <QSqlQuery>
#include <QtNetwork/QTcpServer>


QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private:
    QSqlDatabase db;
    bool initializeDatabase();
    Ui::Widget *ui;
    QTcpServer *tcpServer;
    void initialize();
    void on_pushButton_sendAttachment_clicked();

private slots:
    void newConnection();
    void readData();

};
#endif // WIDGET_H
