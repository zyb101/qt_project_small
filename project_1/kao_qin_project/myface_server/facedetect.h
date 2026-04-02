#ifndef FACEDETECT_H
#define FACEDETECT_H

#include <QObject>
#include <opencv.hpp>
#include <opencv2/core.hpp>
#include <opencv2/objdetect.hpp>
#include <QDebug>
namespace name {
class cv;
}
class facedetect : public QObject
{
    Q_OBJECT
public:
    explicit facedetect(QObject *parent = nullptr);
    int facedetectctrl;
    int faceduration;
    int faceinfosenddelay;
    cv::CascadeClassifier facedetector;
signals:
    void backgeometry(QString);
    void tofaceclassify(cv::Mat);
public slots:
    void faceDetect(cv::Mat);
    void ctrltrue();

};

#endif // FACEDETECT_H
