#include "faceclassify.h"
#include <QDebug>
faceclassify::faceclassify(QObject *parent) : QObject(parent)
{
    seeta::ModelSetting FDModel("/home/wangsiyu/linux/Qt/myface_server/fd_2_00.dat");
    seeta::ModelSetting LDModel("/home/wangsiyu/linux/Qt/myface_server/pd_2_00_pts5.dat");
    seeta::ModelSetting FRModel("/home/wangsiyu/linux/Qt/myface_server/fr_2_10.dat");
    detector = new seeta::FaceDetector(FDModel);
    marker = new seeta::FaceLandmarker(LDModel);
    database = new seeta::FaceDatabase(FRModel);
    recognizer =new seeta::FaceRecognizer(FRModel);
    database->Load("./face1.db");
}

//SeetaImageData faceclassify::matToSeetaRGB(const cv::Mat &img, cv::Mat &buf)
//{
//    SeetaImageData sd;
//    // 统一转为 RGB 3 通道
//    if (img.channels() == 3) {
//        cv::cvtColor(img, buf, cv::COLOR_BGR2RGB);
//    } else if (img.channels() == 4) {
//        cv::cvtColor(img, buf, cv::COLOR_BGRA2RGB);
//    } else if (img.channels() == 1) {
//        cv::cvtColor(img, buf, cv::COLOR_GRAY2RGB); // 转为三通道，保持统一
//    } else {
//        buf = img.clone();
//    }
//    // 保证连续
//    if (!buf.isContinuous()) buf = buf.clone();
//    sd.data = buf.data;
//    sd.channels = 3;
//    sd.height = buf.rows;
//    sd.width = buf.cols;
//    return sd;
//}

int faceclassify::faceRegist(cv::Mat img)
{
    SeetaImageData seetaimg;
    seetaimg.channels=img.channels();
    seetaimg.data=img.data;
    seetaimg.height=img.rows;
    seetaimg.width=img.cols;
//    cv::Mat buf;
//    seetaimg=matToSeetaRGB(img,buf);
    auto faces= detector->detect(seetaimg);
    if(faces.size==0)return -1;
    auto points=marker->mark(seetaimg,faces.data[0].pos);
//    qDebug()<<"face[0].x="<<faces.data[0].pos.x
//            <<"face[0].y="<<faces.data[0].pos.y
//            <<"face[0].width="<<faces.data[0].pos.width
//            <<"face[0].height="<<faces.data[0].pos.height;
    int faceid=database->Register(seetaimg,points.data());
    if(faceid>=0)
    {
        database->Save("./face1.db");
        return faceid;
    }
    else
        return -1;
}

int faceclassify::faceQuery(cv::Mat img)
{
    SeetaImageData seetaimg;
//    cv::Mat buf;
//    seetaimg=matToSeetaRGB(img,buf);
    seetaimg.channels=img.channels();
    seetaimg.data=img.data;
    seetaimg.height=img.rows;
    seetaimg.width=img.cols;
    timer.start();
//    auto t0=std::chrono::steady_clock::now();
    auto faces= detector->detect(seetaimg);
//    auto t1=std::chrono::steady_clock::now();
    if(faces.size==0)
    {
        emit backfaceID(-1);
        return -1;
    }
    auto points=marker->mark(seetaimg,faces.data[0].pos);
//    auto t2=std::chrono::steady_clock::now();
    qDebug()<<__FILE__<<__FUNCTION__<<"faces.size="
           <<faces.size
           <<"face[0].x="<<faces.data[0].pos.x
           <<"face[0].y="<<faces.data[0].pos.y
           <<"face[0].width="<<faces.data[0].pos.width
           <<"face[0].height="<<faces.data[0].pos.height;
    float similarity=0;

    int faceid=database->Query(seetaimg,points.data(),&similarity);
//    int faceid=recognizer->Extract(seetaimg,points.data(),&similarity);
//    auto t11=std::chrono::high_resolution_clock::now();
//    auto t3=std::chrono::steady_clock::now();
    qint64 end=timer.elapsed();
    qDebug()<<__FILE__<<__FUNCTION__<<"faceid="<<faceid<<"similarity="<<similarity<<"time="<<end;
//    qDebug()<<__FILE__<<__FUNCTION__<<"faceid="<<faceid<<"similarity="<<similarity
//           <<"t1-t0="<<std::chrono::duration_cast<std::chrono::milliseconds>(t1-t0).count()
//          <<"t2-t1="<<std::chrono::duration_cast<std::chrono::milliseconds>(t2-t1).count()
//            <<"t3-t2="<<std::chrono::duration_cast<std::chrono::milliseconds>(t3-t2).count();
    if(similarity>0.6)
    {
        emit backfaceID(faceid);
        return faceid;
    }
    else
    {
        emit backfaceID(-1);
        return -1;
    }
}


faceclassify::~faceclassify()
{
    delete detector;
    delete marker;
    delete database;
}


