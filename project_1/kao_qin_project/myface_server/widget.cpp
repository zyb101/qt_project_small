#include "widget.h"
#include "ui_widget.h"
Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    fcy = new faceclassify();
    fdt = new facedetect();
    fdtthread = new QThread(this);
    fcythread = new QThread(this);
    fcy->moveToThread(fcythread);
    fdt->moveToThread(fdtthread);
    fcythread->start();
    fdtthread->start();
    tcpserver.listen(QHostAddress::Any,9999);
    recvsize=0;
    x=150;
    y=80;
    model1.setTable("employee");
//    model2.setTable("checktable");
    model1.setEditStrategy(QSqlTableModel::OnRowChange);
//    model2.setEditStrategy(QSqlTableModel::OnRowChange);
//    model2.select();
    timer= new QTimer(this);
    timer->start(7000);
    connect(timer,&QTimer::timeout,this,&Widget::toFaceClass);
    connect(this,&Widget::tofaceclass,fcy,&faceclassify::faceQuery);
    connect(&tcpserver,&QTcpServer::newConnection,this,&Widget::newConnect);
    connect(this,&Widget::facetofdt,fdt,&facedetect::faceDetect);
    connect(fdt,&facedetect::backgeometry,this,&Widget::recvGeometry);
//    connect(fdt,&facedetect::tofaceclassify,fcy,&faceclassify::faceQuery);
    connect(fcy,&faceclassify::backfaceID,this,&Widget::recvFaceId);
    connect(this,&Widget::nextimagedetect,fdt,&facedetect::ctrltrue);
}

Widget::~Widget()
{
    delete ui;
    delete fcy;
    delete fdt;
}

void Widget::newConnect()
{
    serversocket = tcpserver.nextPendingConnection();
    connect(serversocket,&QAbstractSocket::readyRead,this,&Widget::recvImage);
}

void Widget::recvGeometry(QString msg)
{
//    QByteArray msgarray=msg.toUtf8();
//    QJsonDocument msgdocument= QJsonDocument::fromJson(msgarray,nullptr);
//    QJsonObject msgobject=msgdocument.object();
//    x= msgobject.value("rect_x").toInt();
//    y= msgobject.value("rect_y").toInt();
//    qDebug()<<__FILE__<<__FUNCTION__<<"x="<<x<<"y="<<y;
    serversocket->write(msg.toUtf8());
}


void Widget::recvFaceId(int faceid)
{
    if(faceid<-1)
    {
        QString info=QString("{\"employID\":\" \",\"name\":\" \",\"department\":\" \",\"time\":\" \",\"rect_x\":150,\"rect_y\":80}");
        qDebug()<<"faceid="<<faceid<<info;
        serversocket->write(info.toUtf8());
        timer->stop();
        emit tofaceclass(newestimage.clone());
        timer->start(7000);
        return;
    }
    model1.setFilter(QString("faceID=%1").arg(faceid));
    model1.select();
    if(model1.rowCount()==1)
    {
        QSqlRecord record=model1.record(0);
        QString info=QString("{\"employID\":\"%1\",\"name\":\"%2\",\"department\":\"软件\","
                             "\"time\":\"%3\",\"rect_x\":%4,\"rect_y\":%5}")
                .arg(record.value("employeeID").toString())
                .arg(record.value("name").toString())
                .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"))
                .arg(x).arg(y);
        qDebug()<<__FILE__<<"faceid>=0"<<info;
        serversocket->write(info.toUtf8());
        x=150;
        y=80;
        QSqlQuery query;
        query.prepare("INSERT INTO checktable (name) VALUES (:name)");
        query.bindValue(":name",record.value("name").toString());
        if(!query.exec())
            qDebug()<<"插入失败"<<query.lastError().text();
    }
    emit nextimagedetect();
}

void Widget::toFaceClass()
{
    emit tofaceclass(newestimage.clone());
}
void Widget::recvImage()
{
    QByteArray recvdata;
    QDataStream recvstream(serversocket);
    recvstream.setVersion(QDataStream::Qt_5_12);
    if(recvsize==0)
    {
        if(serversocket->bytesAvailable()<(int)sizeof(recvsize))return;
        recvstream>>recvsize;
    }
    if(serversocket->bytesAvailable()<(qint64)recvsize)return;
    recvdata=serversocket->read(recvsize);
    recvsize=0;
    if(recvdata.isEmpty())return;
    std::vector<uchar> buf(recvdata.begin(),recvdata.end());
    cv::Mat img;
    img=cv::imdecode(buf,cv::IMREAD_COLOR);
    QPixmap image2;
    image2.loadFromData(recvdata,"jpg");
    ui->label->setScaledContents(true);
    ui->label->setPixmap(image2);
    newestimage=img;
    emit facetofdt(img);
}

