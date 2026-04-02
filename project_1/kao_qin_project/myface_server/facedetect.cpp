#include "facedetect.h"

facedetect::facedetect(QObject *parent) : QObject(parent)
{
    facedetector.load("/home/wangsiyu/linux/Qt/myface_server/haarcascade_frontalface_alt2.xml");
    facedetectctrl=1;
    faceduration=0;
    faceinfosenddelay=0;
}

void facedetect::faceDetect(cv::Mat img)
{
    cv::Mat grayimg;
    std::vector<cv::Rect> rectangle;
    cv::cvtColor(img,grayimg,cv::COLOR_BGR2GRAY);
    facedetector.detectMultiScale(grayimg,rectangle,1.1,3,0,cv::Size(150,150));
//    qDebug()<<"facedetectctrl="<<facedetectctrl;
    if(rectangle.size()>0)
    {
        cv::Rect rect=rectangle.at(0);
        QString info=QString("{\"employID\":\" \",\"name\":\" \",\"department\":\" \",\"time\":\" \",\"rect_x\":%1,\"rect_y\":%2}")
        .arg(rect.x).arg(rect.y);
//        qDebug()<<__FILE__<<__FUNCTION__<<"x="<<rect.x<<"y="<<rect.y;
//        if(facedetectctrl)emit backgeometry(info);
        backgeometry(info);
//        if(faceduration>=5)
//        {
//            facedetectctrl=0;
//            faceduration=0;
//            emit tofaceclassify(img);
//        }
    }
//    faceduration++;
    if(rectangle.size()==0)
    {
        faceinfosenddelay++;
        faceduration=0;
        facedetectctrl=1;
        if(faceinfosenddelay>=10)
        {
            faceinfosenddelay=0;
            QString info2=QString("{\"employID\":\" \",\"name\":\" \",\"department\":\" \",\"time\":\" \",\"rect_x\":150,\"rect_y\":80}");
//            qDebug()<<__FILE__<<__FUNCTION__<<info2;
            emit backgeometry(info2);
        }
    }
}

void facedetect::ctrltrue()
{
    facedetectctrl=1;
}
