#include "register.h"
#include "ui_register.h"

Register::Register(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Register)
{
    ui->setupUi(this);
    capture = new cv::VideoCapture();
    timer = new QTimer(this);
    model = new QSqlTableModel();
    model->setEditStrategy(QSqlTableModel::OnRowChange);
    connect(timer,&QTimer::timeout,this,&Register::cameraProcess);
    ui->opencamera->setCheckable(true);
}

Register::~Register()
{
    delete capture;
    delete ui;
}

void Register::on_reset_clicked()
{
    ui->buttonGroup->setExclusive(false);
    ui->nameedit->clear();
    ui->addedit->clear();
    ui->phoneedit->clear();
    ui->headphotoadd->clear();
    ui->headphoto->clear();
    ui->birthedit->setDate(QDate(2000,1,1));
    ui->man->setChecked(false);
    ui->woman->setChecked(false);
    ui->buttonGroup->setExclusive(true);
}

void Register::on_opencamera_clicked()
{
    if(ui->opencamera->text()=="打开摄像头")
    {
        ui->opencamera->setText("关闭摄像头");
        ui->opencamera->setChecked(true);
        timer->start(60);
    }
    else
    {
        ui->opencamera->setText("打开摄像头");
        ui->opencamera->setChecked(false);
        ui->headphoto->clear();
        timer->stop();
    }
}

void Register::cameraProcess()
{
    if(!capture->isOpened())
    {
        if(!capture->open(0))
        {
            qDebug()<<"摄像头打开失败";
            return;
        }
    }
    *capture>>img;
    QPixmap image;
    if(img.cols)
    {
        image=QPixmap::fromImage(QImage(img.data,img.cols,img.rows,img.step,QImage::Format_RGB888).rgbSwapped());
    }
    ui->headphoto->setScaledContents(true);
    ui->headphoto->setPixmap(image);
}

void Register::on_takephoto_clicked()
{
    QString headfile = QString("./employeeheadimage/%1.png").arg(QString(ui->nameedit->text().toUtf8().toBase64()));
    ui->headphotoadd->setText(headfile);
    cv::imwrite(headfile.toUtf8().data(),img);
    timer->stop();
    ui->opencamera->setText("打开摄像头");
    capture->release();

}

void Register::on_regist_clicked()
{
    //注册人脸
    cv::Mat img;
    faceclassify classifier;
    img = cv::imread(ui->headphotoadd->text().toUtf8().data());
    int faceid= classifier.faceRegist(img);
    qDebug()<<"faecid="<<faceid;
    if(faceid<0)
    {
        QMessageBox::information(this,"注册提示","人脸注册失败");
        return;
    }
    model->setTable("employee");
    QSqlRecord record=model->record();
    record.setValue("name",ui->nameedit->text());
    record.setValue("sex",ui->man->isChecked()?"男":"女");
    record.setValue("birthday",ui->birthedit->text());
    record.setValue("address",ui->addedit->text());
    record.setValue("phone",ui->phoneedit->text());
    record.setValue("faceID",faceid);
    record.setValue("headfile",QString(ui->headphotoadd->text().toUtf8().toBase64()));
    bool ifsave = model->insertRecord(-1,record);
    if(ifsave)QMessageBox::information(this,"注册提示","注册成功");
    else QMessageBox::information(this,"注册提示","注册失败");
}

void Register::on_selectfromdir_clicked()
{
    QString filepath = QFileDialog::getOpenFileName(this);
    ui->headphotoadd->setText(filepath);
    QPixmap pixmap(filepath);
    ui->headphoto->setScaledContents(true);
    ui->headphoto->setPixmap(pixmap);
}
