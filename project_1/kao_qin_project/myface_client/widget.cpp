#include "widget.h"
#include "ui_widget.h"
#include <QJsonDocument>
#include <QJsonObject>
Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    flag=0;
    connecttimer = new QTimer(this);
    cameratimer = new QTimer(this);
    clientsocket = new QTcpSocket(this);
    videocapture = new cv::VideoCapture();
    initDevice();
}

void Widget::initDevice()
{

    qDebug()<<"lines="<<__LINE__;
    if(videocapture->open(0))qDebug()<<"打开摄像头成功";
    connect(cameratimer,&QTimer::timeout,this,&Widget::cameraProgress);
    connect(connecttimer,&QTimer::timeout,this,&Widget::toConnect);
    connect(clientsocket,&QTcpSocket::connected,this,&Widget::connected);
    connect(clientsocket,&QTcpSocket::disconnected,this,&Widget::disconnected);
    connect(clientsocket,&QTcpSocket::readyRead,this,&Widget::recvInfo);
    connecttimer->start(5000);
    cameratimer->start(100);
    ui->checksuccess->hide();
    ui->checkfail->hide();
}

void Widget::connected()
{
    connecttimer->stop();
    qDebug()<<"已连接";
}

void Widget::disconnected()
{
    connecttimer->start();
    qDebug()<<"已断开连接";
}

void Widget::recvInfo()
{
    QByteArray recvarray=clientsocket->readAll();
    QJsonDocument recvdocument =QJsonDocument::fromJson(recvarray,nullptr);
    QJsonObject recvobject=recvdocument.object();
    QString name=recvobject.value("name").toString();
    QString employeeid=recvobject.value("employID").toString();
    QString department=recvobject.value("department").toString();
    QString time=recvobject.value("time").toString();
    int x=(recvobject.value("rect_x").toInt()>0)?recvobject.value("rect_x").toInt():150;
    int y=(recvobject.value("rect_y").toInt()>0)?recvobject.value("rect_y").toInt():80;
    qDebug()<<__FILE__<<"name="<<name<<"employeeid="<<employeeid;
//    qDebug()<<"move前"<<ui->checkinghead->geometry().x()<<","<<ui->checkinghead->geometry().y();
    ui->checkinghead->move(x,y);
    qDebug()<<"x="<<x<<"y="<<y;
    if(name==" ")
    {
        ui->checkinghead->setStyleSheet("border-image:url(:/image/cycle1.png)");
        if(flag>=5)
            ui->checksuccess->hide();

        if(flag>=12)
        {
            ui->nameinfo->clear();
            ui->deinfo->clear();
            ui->numberinfo->clear();
            ui->timeinfo->clear();
            ui->checkedhead->clear();
            flag=0;
        }
        flag++;
    }
    if(name!=" ")
    {
        ui->checkinghead->setStyleSheet("border-image:url(:/image/cycle2.png)");
        ui->nameinfo->setText(name);
        ui->deinfo->setText(department);
        ui->numberinfo->setText(employeeid);
        ui->timeinfo->setText(time);
        cv::imwrite("./face.jpg",img);
        ui->checkedhead->setStyleSheet("border-radius:70px;border-image:url(./face.jpg);");
        ui->checksuccess->show();
        flag=0;
    }
}


void Widget::toConnect()
{
    clientsocket->connectToHost(QHostAddress("172.29.49.164"),9999);
    qDebug()<<"正在连接";
}


void Widget::cameraProgress()
{
    *videocapture>>img;
//    qDebug()<<"lines="<<__LINE__;
    if(!img.cols)return;
    /* 主窗口展示采集的图像 */
    QPixmap image = QPixmap::fromImage(QImage(img.data,img.cols,img.rows,img.step,QImage::Format_RGB888).rgbSwapped());
    ui->mainscreen->setPixmap(image);
    /* 发送图像数据到服务端 */
    std::vector<uchar> buf;
    cv::imencode(".jpg",img,buf);
    QByteArray senddata;
//    QByteArray senddata((const char*)buf.data(),buf.size());
    QDataStream sendstream(&senddata ,QIODevice::WriteOnly);
    sendstream.setVersion(QDataStream::Qt_5_12);
    sendstream<<(quint32)buf.size();
    senddata.append((const char*)buf.data(),buf.size());
    clientsocket->write(senddata);
}


Widget::~Widget()
{
    delete ui;
    delete videocapture;
}

