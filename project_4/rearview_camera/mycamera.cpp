#include "mycamera.h"

mycamera::mycamera(QObject *parent) : QObject(parent)
{
    vcapture = new cv::VideoCapture();
    timer = new QTimer(this);
    connect(timer,&QTimer::timeout,this,&mycamera::screenChange);
}

mycamera::~mycamera()
{
    delete vcapture;
    vcapture = NULL;
}

void mycamera::deviceChange(int index)
{
    vcapture->open(index);
}

void mycamera::screenChange()
{
    if(!vcapture->isOpened())
    {
        timer->stop();
        return;
    }
    cv::Mat frame;
    *vcapture >> frame;
    if(frame.type() == CV_8UC3)
    {
        static cv::Mat image;
        cv::cvtColor(frame , image ,CV_BGR2RGB ,0);
        QImage image2((const uchar *)image.data,image.cols,image.rows,image.step,QImage::Format_RGB888);
        emit imageShifted(image2);
    }
}

