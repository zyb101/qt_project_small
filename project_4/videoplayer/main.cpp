#include "widget.h"
#include <QFile>
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QFile file(":/style/style.qss");
    if(file.exists())
    {
        file.open(QFile::ReadOnly);
        QString style=QLatin1String(file.readAll());
        qApp->setStyleSheet(style);
        file.close();
    }
    Widget w;
    w.show();
    return a.exec();
}
