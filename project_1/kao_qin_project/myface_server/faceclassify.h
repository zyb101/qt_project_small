#ifndef FACECLASSIFY_H
#define FACECLASSIFY_H

#include <QObject>
#include <seeta/FaceDatabase.h>
#include <seeta/FaceDetector.h>
#include <seeta/FaceLandmarker.h>
#include <seeta/FaceRecognizer.h>
#include <seeta/FaceTracker.h>
#include <opencv.hpp>
#include <QElapsedTimer>
#include <chrono>
//#include "widget.h"
namespace name {
 class cv;
}
class faceclassify : public QObject
{
    Q_OBJECT
public:
    explicit faceclassify(QObject *parent = nullptr);
    int faceRegist(cv::Mat);
    int faceQuery(cv::Mat);
//    SeetaImageData matToSeetaRGB(const cv::Mat&, cv::Mat&);
    ~faceclassify();
    QElapsedTimer timer;
signals:
    void backfaceID(int);
private:
    seeta::FaceDatabase *database;
    seeta::FaceDetector *detector;
    seeta::FaceLandmarker *marker;
    seeta::FaceRecognizer *recognizer;
};

#endif // FACECLASSIFY_H
