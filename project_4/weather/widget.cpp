#include "widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    weather=new Weather(this);
    weather->show();
}

Widget::~Widget()
{
}

