#include <QApplication>
#include "home.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    home w;
    w.setWindowTitle("kakarot");
    w.hide();

    return a.exec();
}
