#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QThread>
#include <QTcpSocket>
#include <QHostAddress>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect.hpp>
#include <opencv2/highgui.hpp>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTimer>
#include <QDebug>
namespace name {
  class cv;
}
QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    QTcpSocket *clientsocket;
    cv::VideoCapture *videocapture;
    QTimer *connecttimer,*cameratimer;
    int flag;
    void cameraProgress();
    cv::Mat img;
private:
    Ui::Widget *ui;
    void initDevice();
private slots:
    void toConnect();
    void connected();
    void disconnected();
    void recvInfo();
};
#endif // WIDGET_H
