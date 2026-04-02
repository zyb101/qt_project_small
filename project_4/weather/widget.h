#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <weather.h>
class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    Weather *weather;
};
#endif // WIDGET_H
