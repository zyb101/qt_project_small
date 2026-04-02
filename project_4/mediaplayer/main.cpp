#include "widget.h"

#include <QApplication>
#include <QFile>
int main(int argc, char *argv[])
{
    qputenv("QT_IM_MODULE", QByteArray("qtvirtualkeyboard"));
    QApplication a(argc, argv);
    QFile file("/home/wangsiyu/linux/Qt/mediaplayer/style.qss");
    if(file.exists())
    {
        file.open(QFile::ReadOnly);
        QString stylesheet=QLatin1String(file.readAll());
        qApp->setStyleSheet(stylesheet);
        file.close();
    }
    Widget w;
    w.show();
    return a.exec();
}
