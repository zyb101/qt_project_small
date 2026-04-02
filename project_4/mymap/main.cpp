#include "baidumap.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    BaiduMap w;
    w.show();
    return a.exec();
}
