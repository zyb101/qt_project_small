#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_StyledBackground,true);
    init();
    scanVideo();
    connect(videoplayer,&QMediaPlayer::stateChanged,this,&Widget::videoplayerStateChanged);
    connect(videoplaylist,&QMediaPlaylist::currentIndexChanged,this,&Widget::videoplaylistCurrentIndexChanged);
    connect(ui->playlist,&QListWidget::currentRowChanged,this,&Widget::playlistCurrentRowChanged);
    connect(videoplayer,&QMediaPlayer::durationChanged,this,&Widget::videoplayerDurationChanged);
    connect(videoplayer,&QMediaPlayer::positionChanged,this,&Widget::videoplayerPositionChanged);
    connect(ui->slider_play,&QSlider::sliderReleased,this,&Widget::sliderplayReleased);
    connect(ui->slider_volume,&QSlider::sliderReleased,this,&Widget::slidervolumeReleased);
}

Widget::~Widget()
{
    delete ui;
}

void Widget::init()
{
    playwidget= new QVideoWidget(ui->widget);
//    playwidget->setMinimumSize(500,480);
//    playwidget->setStyleSheet("border-image:none;"
//                              "background:transparent;"
//                              "border:none");
    ui->horizontalLayout->insertWidget(0,playwidget);
    videoplayer=new QMediaPlayer(this);
    videoplaylist= new QMediaPlaylist(this);
    videoplayer->setPlaylist(videoplaylist);
    videoplaylist->setPlaybackMode(QMediaPlaylist::Loop);
    ui->slider_volume->setRange(0,100);
    videoplayer->setVolume(30);
    ui->slider_volume->setValue(30);
    videoplayer->setVideoOutput(playwidget);
    ui->btn_play->setCheckable(true);
    ui->btn_screen->setCheckable(true);
    ui->widget->setLayout(ui->horizontalLayout);
    visiable=true;
}

void Widget::scanVideo()
{
    QDir dir(QApplication::applicationDirPath()+"/myvideo");
    QDir abspath=dir.absolutePath();
    if(abspath.exists())
    {
        QStringList filter;
        filter<<"*.mp4"<<"*.mkv"<<"*.wmv"<<"*.avi";
        QFileInfoList list=abspath.entryInfoList(filter,QDir::Files);
        for(int i=0;i<list.count();i++)
        {
            VideoInfo videoinfo;
            videoinfo.filename=QString::fromUtf8(list.at(i).fileName().toUtf8().data());
            videoinfo.filepath=QString::fromUtf8(list.at(i).filePath().toUtf8().data());
            if(videoplaylist->addMedia(QUrl::fromLocalFile(videoinfo.filepath)))
            {
                videoInfoList.push_back(videoinfo);
                ui->playlist->addItem(videoinfo.filename);
            }
            else
                qDebug()<<videoplaylist->errorString().toUtf8().data();
        }
    }
}


void Widget::on_btn_screen_clicked(bool checked)
{
    ui->listwidget->setVisible(!checked);
    ui->toolwidget->setVisible(!checked);
}

void Widget::mousePressEvent(QMouseEvent *event)
{
    QRect rect(0,this->height()-ui->toolwidget->height(),this->width(),ui->toolwidget->height());
    if(ui->btn_screen->isChecked())
    {
        qDebug()<<"ui->btn_screen->isChecked()?"<<ui->btn_screen->isChecked();
        ui->toolwidget->setVisible(visiable);
        visiable=!visiable;
    }
    else
        ui->toolwidget->setVisible(true);
}

void Widget::on_btn_play_clicked()
{
    int state=videoplayer->state();
    switch (state) {
    case QMediaPlayer::StoppedState:
        videoplayer->play();
        break;
    case QMediaPlayer::PausedState:
        videoplayer->play();
        break;
    case QMediaPlayer::PlayingState:
        videoplayer->pause();
        break;
    default:
        break;
    }
}

void Widget::on_btn_next_clicked()
{
    videoplayer->stop();
    videoplaylist->next();
    videoplayer->play();
}

void Widget::videoplayerStateChanged()
{
    int state=videoplayer->state();
    switch (state) {
    case QMediaPlayer::StoppedState:
        ui->btn_play->setChecked(false);
        break;
    case QMediaPlayer::PausedState:
        ui->btn_play->setChecked(false);
        break;
    case QMediaPlayer::PlayingState:
        ui->btn_play->setChecked(true);
        break;
    default:
        break;
    }
}

void Widget::videoplaylistCurrentIndexChanged(int index)
{
    ui->playlist->setCurrentRow(index);
}

void Widget::playlistCurrentRowChanged(int index)
{
    videoplayer->stop();
    videoplaylist->setCurrentIndex(index);
    videoplayer->play();
}

void Widget::on_btn_volume_down_clicked()
{
    ui->slider_volume->setValue(ui->slider_volume->value()-10);
    videoplayer->setVolume(ui->slider_volume->value());
}

void Widget::videoplayerDurationChanged(qint64 duration)
{
    int time=duration/1000;
    ui->slider_play->setRange(0,time);
    int min=time/60;
    int sec=time%60;
    if(min>=10&&sec>=10)
        ui->slider_play_righttime->setText("/"+QString::number(min)+":"+QString::number(sec));
    if(min<10&&sec>=10)
        ui->slider_play_righttime->setText("/0"+QString::number(min)+":"+QString::number(sec));
    if(min>=10&&sec<10)
        ui->slider_play_righttime->setText("/"+QString::number(min)+":0"+QString::number(sec));
    if(min<10&&sec<10)
        ui->slider_play_righttime->setText("/0"+QString::number(min)+":0"+QString::number(sec));
}

void Widget::videoplayerPositionChanged(qint64 duration)
{
    int time=duration/1000;
    ui->slider_play->setValue(time);
    int min=time/60;
    int sec=time%60;
    if(min>=10&&sec>=10)
        ui->slider_play_lefttime->setText(QString::number(min)+":"+QString::number(sec));
    if(min<10&&sec>=10)
        ui->slider_play_lefttime->setText("0"+QString::number(min)+":"+QString::number(sec));
    if(min>=10&&sec<10)
        ui->slider_play_lefttime->setText(QString::number(min)+":0"+QString::number(sec));
    if(min<10&&sec<10)
        ui->slider_play_lefttime->setText("0"+QString::number(min)+":0"+QString::number(sec));
}

void Widget::sliderplayReleased()
{
    videoplayer->setPosition(ui->slider_play->value()*1000);
}

void Widget::slidervolumeReleased()
{
    videoplayer->setVolume(ui->slider_volume->value()*1000);
}

void Widget::on_btn_volume_up_clicked()
{
    ui->slider_volume->setValue(ui->slider_volume->value()+10);
    videoplayer->setVolume(ui->slider_volume->value());
}
