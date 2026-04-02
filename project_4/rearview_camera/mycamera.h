#ifndef MYCAMERA_H
#define MYCAMERA_H

#include <QObject>
#include <QTimer>
#include <QDebug>
#include <QImage>
#include <QFile>
#include <QDir>
#include "widget.h"
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
namespace cv {
class VideoCapture;
class Mat;
}
class mycamera : public QObject
{
    Q_OBJECT
public:
    explicit mycamera(QObject *parent = nullptr);
    cv::VideoCapture *vcapture;
    QTimer *timer;
    ~mycamera();
signals:
    void imageShifted(QImage &);
public slots:
    void deviceChange(int);
private slots:
    void screenChange(void);
};

#endif // MYCAMERA_H
