#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    mediaInit();
    scanSongs();
    connect(ui->nowbutton,&QPushButton::clicked,this,&Widget::to_present_music);
    connect(ui->leftbutton,&QPushButton::clicked,this,&Widget::to_privious_music);
    connect(ui->rightbutton,&QPushButton::clicked,this,&Widget::to_next_music);
    connect(ui->listWidget,&QListWidget::itemClicked,this,&Widget::listWidgetItemChanged);
    connect(musicPlayerList,&QMediaPlaylist::currentIndexChanged,this,&Widget::QMediaPlaylistCurrentIndixChanged);
    connect(musicPlayer,&QMediaPlayer::durationChanged,this,&Widget::musicPlayerDuriationChanged);
    connect(musicPlayer,&QMediaPlayer::positionChanged,this,&Widget::musicPlayerPositionChanged);
    connect(musicPlayer,&QMediaPlayer::stateChanged,this,&Widget::mediaPlayerStateChanged);
    connect(ui->slider,&QSlider::sliderReleased,this,&Widget::sliderReleased);
    connect(SongSearchManager,&QNetworkAccessManager::finished,this,&Widget::searchResult);
    ui->nowbutton->setStyleSheet("QPushButton{""border-image:url(:/images/play.png)""}"
                                 "QPushButton:checked{""border-image:url(:/images/stop.png)""}"
                                 "QPushButton:hover{""border-image:url(:/images/play_hover.png)""}"
                                 "QPushButton:checked:hover{""border-image:url(:/images/stop_hover.png)""}");
    ui->btn_favorite->setCheckable(true);
    ui->btn_menu->setCheckable(true);
    ui->btn_mode->setCheckable(true);
    ui->btn_volume->setCheckable(true);
    ui->searchbutton_3->setCheckable(true);
    searchwidget = new QWidget(this);
    searchwidget->setGeometry(260,53,280,345);
    searchlistwidget = new QListWidget(searchwidget);
    searchlistwidget->setGeometry(0,0,280,295);
    searchplay =new QPushButton(searchwidget);
    searchdownload = new QPushButton(searchwidget);
    searchplay->setGeometry(0,295,140,50);
    searchdownload->setGeometry(140,295,140,50);
    searchdownload->setText("下载");
    searchplay->setText("播放");
    searchwidget->hide();
    connect(searchplay,&QPushButton::clicked,this,&Widget::searchPlay);
    connect(searchdownload,&QPushButton::clicked,this,&Widget::searchDownload);
}

Widget::~Widget()
{
    delete ui;
}

void Widget::mediaInit()
{
    SongSearchManager = new QNetworkAccessManager(this);
    SongDownloadManager = new QNetworkAccessManager(this);
    musicPlayer= new QMediaPlayer(this);
    musicPlayerList = new QMediaPlaylist(this);
    musicPlayerList->clear();
    musicPlayer->setPlaylist(musicPlayerList);
    ui->listWidget->setFocus();
    ui->nowbutton->setCheckable(true);
    musicPlayerList->setPlaybackMode(QMediaPlaylist::Loop);
}

void Widget::scanSongs()
{
    QStringList filter;
    filter<<"*.mp3";
    MusicInfo musicinfo;
    QDir dir(QCoreApplication::applicationDirPath()+"/mymusic");
    QDir absolutedir(dir.absolutePath());
    qDebug()<<dir.absolutePath();
    if(absolutedir.exists())
    {
        QFileInfoList list=absolutedir.entryInfoList(filter,QDir::Files);
        for(int i=0;i<list.size();i++)
        {
            QString filename=QString::fromUtf8(list.at(i).fileName().replace(".mp3"," ").toUtf8().data());
            musicinfo.mediaName=filename+"\n"+filename.split("-").at(1);
            QString filepath=QString::fromUtf8(list.at(i).filePath().toUtf8().data());
            musicinfo.mediaPath=filepath;
            qDebug()<<musicinfo.mediaName;
            qDebug()<<musicinfo.mediaPath;
            if(musicPlayerList->addMedia(QUrl::fromLocalFile(musicinfo.mediaPath)))
            {
                musicInfoList.append(musicinfo);
                ui->listWidget->addItem(musicinfo.mediaName);
            }
            else
            {
                qDebug()<<musicPlayerList->errorString()<<endl;
            }
        }
    }
}

void Widget::to_privious_music()
{
    musicPlayer->stop();
    musicPlayerList->previous();
    musicPlayer->play();
}

void Widget::to_present_music()
{
    if(musicPlayer->state()==QMediaPlayer::StoppedState)
        musicPlayer->play();
    else if(musicPlayer->state()==QMediaPlayer::PlayingState)
        musicPlayer->pause();
    else if(musicPlayer->state()==QMediaPlayer::PausedState)
        musicPlayer->play();
}

void Widget::to_next_music()
{
    musicPlayer->stop();
    musicPlayerList->next();
    musicPlayer->play();
}

void Widget::QMediaPlaylistCurrentIndixChanged(int index)
{
    if(index<0)return;
    ui->nowbutton->setChecked(false);
    qApp->processEvents();
    QTimer::singleShot(1000,this,[this](){
       ui->nowbutton->setChecked(true);
    });
    ui->listWidget->setCurrentRow(index);
}

void Widget::listWidgetItemChanged(QListWidgetItem *item)
{
    musicPlayer->stop();
    musicPlayerList->setCurrentIndex(ui->listWidget->row(item));
    musicPlayer->play();
}

void Widget::musicPlayerDuriationChanged(qint64 duration)
{
    int time=duration/1000;
    ui->slider->setRange(0,time);
    int minute=time/60;
    int second=time%60;
    QString maxtime;
    if(minute>=10 && second>=10)
        maxtime=QString::number(minute)+":"+QString::number(second);
    if(minute>=10 && second<10)
        maxtime=QString::number(minute)+":0"+QString::number(second);
    if(minute<10 && second>=10)
        maxtime="0"+QString::number(minute)+":"+QString::number(second);
    if(minute<10 && second<10)
        maxtime="0"+QString::number(minute)+":0"+QString::number(second);
    ui->maxtime->setText(maxtime);
}

void Widget::musicPlayerPositionChanged(qint64 currenttime)
{
    int time=currenttime/1000;
    int minute=time/60;
    int second=time%60;
    QString maxtime;
    if(minute>=10 && second>=10)
        maxtime=QString::number(minute)+":"+QString::number(second);
    if(minute>=10 && second<10)
        maxtime=QString::number(minute)+":0"+QString::number(second);
    if(minute<10 && second>=10)
        maxtime="0"+QString::number(minute)+":"+QString::number(second);
    if(minute<10 && second<10)
        maxtime="0"+QString::number(minute)+":0"+QString::number(second);
    ui->currenttime->setText(maxtime);
    ui->slider->setValue(time);
}

void Widget::sliderReleased()
{
    musicPlayer->setPosition(ui->slider->value()*1000);
}

void Widget::mediaPlayerStateChanged(QMediaPlayer::State state)
{
    switch (state) {
        case QMediaPlayer::StoppedState:
            ui->nowbutton->setChecked(false);
            break;
        case QMediaPlayer::PlayingState:
//            ui->nowbutton->setChecked(true);
            break;
        case QMediaPlayer::PausedState:
            ui->nowbutton->setChecked(false);
            break;
    }
}

void Widget::on_searchbutton_clicked()
{
    QString Songname=ui->searchline->text();
    QUrl searchurl(Url_String.arg(Songname));
    QNetworkRequest SongNetworkRequest;
    SongNetworkRequest.setUrl(searchurl);
    SongSearchManager->get(SongNetworkRequest);
}

void Widget::searchResult(QNetworkReply *reply)
{
    QByteArray byteArray = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(byteArray);
    if(!doc.isObject()){
        qDebug()<<"Netjson not an jsonObject!";
        return;
    }
    QJsonObject obj = doc.object();
    QJsonObject val = obj.value("result").toObject();
    QJsonArray songs = val.value("songs").toArray();
    searchlistwidget->clear();
    songsVector.clear();
    for (int i=0; i<5; i++) {
        QJsonObject singleSong = songs.at(i).toObject();
        song = new Song();
        song->setAlbumName(singleSong.value("album").toObject().value("name").toString());
        song->setDuration(singleSong.value("duration").toInt());
        song->setSingerName(singleSong.value("artists").toArray()[0].toObject().value("name").toString());
        song->setSongId(QString::number(singleSong.value("id").toInt()));
        song->setSongName(singleSong.value("name").toString());
        songsVector.append(song);
        searchlistwidget->addItem(song->getSongName()+QString("_")+song->getSingerName()+QString("_")+song->getAlbumName());
    }
    qDebug()<<"*****************************/n";




}

Song::Song()
{

}

Song::Song(QString SongName, QString SongId, QString AlbumName, QString SingerName, int duration)
{
    this->SongName = SongName;
    this->SongId = SongId;
    this->AlbumName = AlbumName;
    this->SingerName = SingerName;
    this->duration = duration;
}

const QString &Song::getSongName() const
{
    return this->SongName;
}

void Song::setSongName(const QString &newSongName)
{
    this->SongName = newSongName;
}

void Song::setSongId(const QString &newSongId)
{
    this->SongId = newSongId;
    this->SongDownloadUrl = this->Song_DownloadBaseUrl.arg(newSongId);
}

const QString &Song::getAlbumName() const
{
    return this->AlbumName;
}

void Song::setAlbumName(const QString &newAlbumName)
{
    this->AlbumName = newAlbumName;
}

const QString &Song::getSingerName() const
{
    return this->SingerName;
}

void Song::setSingerName(const QString &newSingerName)
{
    this->SingerName = newSingerName;
}

const QString &Song::getTime() const
{
    return this->Time;
}

void Song::setDuration(int newDuration)
{
    this->duration = newDuration;
    int time=this->duration/1000;
    this->Time = QString("%1:%2").arg(QString::number(time/60),QString::number(time%60));
}
const QString &Song::getSongDownloadUrl() const
{
    return this->SongDownloadUrl;
}

void Widget::on_searchbutton_3_clicked(bool checked)
{
    if(checked)
    {
        ui->searchbutton_3->setText("关闭搜索列表");
        searchwidget->show();
    }
    else
    {
        ui->searchbutton_3->setText("打开搜索列表");
        searchwidget->hide();
    }
}

void Widget::searchPlay()
{
    int index = searchlistwidget->currentRow();
    QUrl playurl(songsVector.at(index)->getSongDownloadUrl());
    musicPlayer->setMedia(playurl);
    musicPlayer->play();
}

void Widget::searchDownload()
{
    int index = searchlistwidget->currentRow();
    QString songname=songsVector.at(index)->getSongName();
    QString singername=songsVector.at(index)->getSingerName();
    QUrl downloadurl(songsVector.at(index)->getSongDownloadUrl());
    QNetworkRequest request(downloadurl);
    request.setAttribute(QNetworkRequest::FollowRedirectsAttribute,true);
    QNetworkReply *reply = SongDownloadManager->get(request);
    connect(SongDownloadManager,&QNetworkAccessManager::finished,this,[=](QNetworkReply *reply){
        QByteArray data = reply->readAll();
        QString filePath = QCoreApplication::applicationDirPath() + "/mymusic/" + songname +"-"+ singername+ ".mp3";
        QFile file(filePath);
        if (file.open(QIODevice::WriteOnly)) {
            file.write(data);
            file.close();
        }
        MusicInfo info;
        info.mediaName=songname +"-"+ singername;
        info.mediaPath=QCoreApplication::applicationDirPath() + "/mymusic/" + songname +"-"+ singername+ ".mp3";
        if(musicPlayerList->addMedia(QUrl::fromLocalFile(info.mediaPath)))
        {
            musicInfoList.append(info);
            ui->listWidget->addItem(info.mediaName);
        }
        else
        {
            qDebug()<<musicPlayerList->errorString()<<endl;
            qDebug()<<"Error number:"<<musicPlayerList->error()<<endl;
        }
        reply->deleteLater();
    });
}
