#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QDebug>
#include <QTcpServer>
#include <QTcpSocket>
#include "faceclassify.h"
#include "facedetect.h"
#include <QThread>
#include <QSqlRecord>
#include <QSqlQuery>
#include <QSqlTableModel>
#include <QDateTime>
#include <QJsonObject>
#include <QJsonDocument>
#include <QPixmap>
#include <QSqlError>
#include <QTimer>
#include <QMap>
QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE
class Widget : public QWidget
{
    Q_OBJECT
public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    faceclassify *fcy;
    facedetect *fdt;
    QTcpServer tcpserver;
    QTcpSocket *serversocket;
    QThread *fcythread,*fdtthread;
    QSqlTableModel model1;
//    QSqlTableModel model2;
    int x,y;
    quint32 recvsize;
    QTimer *timer;
    cv::Mat newestimage;
    QMap<int,QDateTime> lastseen;
private:
    Ui::Widget *ui;
signals:
    void nextimagedetect();
    void facetofdt(cv::Mat);
    void tofaceclass(cv::Mat);
public slots:
    void newConnect();
    void recvGeometry(QString);
    void recvFaceId(int);
    void recvImage();
    void toFaceClass();

};
#endif // WIDGET_H
