#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    ui->on_off->setCheckable(true);
    mcamera = new mycamera(this);
    ifopen=false;
    scanAddDevice();
    connect(ui->comboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),mcamera,&mycamera::deviceChange);
    connect(mcamera ,&mycamera::imageShifted,this,&Widget::showImage);
    connect(ui->photograph ,&QPushButton::clicked,this,&Widget::saveImage);
    connect(ui->on_off,&QPushButton::clicked,this,&Widget::startcamera);
}


void Widget::scanAddDevice()
{
    QDir dir("/dev");
    QStringList filter;
    filter<<"video*";
    QFileInfoList list=dir.entryInfoList(filter,QDir::System |QDir::NoSymLinks);
    for(auto info :list)
    {
        qDebug()<<info.absoluteFilePath();
        ui->comboBox->addItem(info.absoluteFilePath());
    }

}

void Widget::showImage(QImage &image2)
{
    QPixmap mainimage;
    newestimage=image2;
    mainimage = QPixmap::fromImage(image2);
    painter = new QPainter(&mainimage);
    painter->setRenderHint(QPainter::Antialiasing,true);
    painter->setPen(QPen(Qt::gray,6));
    int w=mainimage.width();
    int h=mainimage.height();
    painter->drawLine(QPoint(w/2-300,0),QPoint(w/2-100,h));
    painter->drawLine(QPoint(w/2+300,0),QPoint(w/2+100,h));
    painter->setPen(QPen(Qt::green,6));
    painter->drawLine(QPoint(w/2-270,60),QPoint(w/2+270,60));
    painter->setPen(QPen(Qt::yellow,6));
    painter->drawLine(QPoint(w/2-211,200),QPoint(w/2+211,200));
    painter->setPen(QPen(Qt::red,6));
    painter->drawLine(QPoint(w/2-153,340),QPoint(w/2+153,340));
    ui->mainscreen->setPixmap(mainimage.scaled(ui->mainscreen->size(),
                            Qt::KeepAspectRatio,Qt::SmoothTransformation));
}

void Widget::startcamera(bool clicked)
{
    ifopen=clicked;
    if(clicked)
    {
        if(mcamera->vcapture->isOpened())
            mcamera->vcapture->release();

        mcamera->vcapture->open(ui->comboBox->currentText().toStdString());
        ui->on_off->setText("关闭相机");
        ui->on_off->setChecked(true);
        mcamera->timer->start(33);
    }
    else
    {
        mcamera->timer->stop();
        if(mcamera->vcapture->isOpened())
            mcamera->vcapture->release();
        ui->on_off->setText("打开相机");
        ui->on_off->setChecked(false);
    }
}

void Widget::saveImage()
{
    if(!newestimage.isNull())
    {
        QString saveadd=QCoreApplication::applicationDirPath()+"/test.png";
        qDebug()<<QCoreApplication::applicationDirPath();
        newestimage.save(saveadd,"PNG",-1);
        ui->album->setPixmap(QPixmap::fromImage(newestimage));
        ui->album->setScaledContents(true);
    }
}
Widget::~Widget()
{
    delete ui;
}

