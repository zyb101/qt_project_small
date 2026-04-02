#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include "mycamera.h"
#include <QComboBox>
#include <QDir>
#include <QPixmap>
#include <QImage>
#include <QDebug>
#include <QPainter>
#include <QPen>
QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    void scanAddDevice(void);
    class mycamera *mcamera;
    QImage newestimage;
    QPainter *painter;
    bool ifopen;
private:
    Ui::Widget *ui;
signals:
    void on_on_off_clicked(bool);
private slots:
    void showImage(QImage &);
    void startcamera(bool);
    void saveImage();
};
#endif // WIDGET_H
