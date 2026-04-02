#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QMediaPlayer>
#include <QMediaPlaylist>
#include <QFile>
#include <QDebug>
#include <QListWidgetItem>
#include <QDir>
#include <QString>
#include <QFileInfoList>
#include <QVector>
#include <QThread>
#include <QTimer>
#include <QListWidget>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrl>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QVector>
#include <QPushButton>
QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

struct MusicInfo
{
    QString mediaName;
    QString mediaPath;
};


class Song
{
public:
    Song();
    Song(QString SongName,QString SongId,QString AlbumName,QString SingerName,int duration);
    const QString &getSongName() const;
    void setSongName(const QString &newSongName);
    void setSongId(const QString &newSongId);
    const QString &getAlbumName() const;
    void setAlbumName(const QString &newAlbumName);
    const QString &getSingerName() const;
    void setSingerName(const QString &newSingerName);
    const QString &getTime() const;
    void setDuration(int newDuration);
    const QString &getSongDownloadUrl() const;

private:
    QString SongName;
    QString SongId;
    QString AlbumName;
    QString SingerName;
    QString Time;
    QString SongDownloadUrl;
    //QString LyricDownloadUrl;
    QString Song_DownloadBaseUrl = "http://music.163.com/song/media/outer/url?id=%1.mp3";
    //QString Lyric_DownloadBaseUrl = "https://api.imjad.cn/cloudmusic/?type=lyric&id=%1";
    int duration;
};


class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    QMediaPlayer *musicPlayer;
    QMediaPlaylist *musicPlayerList;
    QVector<MusicInfo> musicInfoList;
    QListWidget *searchlistwidget;
    QWidget *searchwidget;
    QPushButton *searchplay,*searchdownload;
    void mediaInit();
    void scanSongs();
private slots:
    void to_privious_music();
    void to_present_music();
    void to_next_music();
    void QMediaPlaylistCurrentIndixChanged(int );
    void listWidgetItemChanged(QListWidgetItem *);
    void musicPlayerDuriationChanged(qint64);
    void musicPlayerPositionChanged(qint64);
    void sliderReleased();
    void mediaPlayerStateChanged(QMediaPlayer::State);
    void on_searchbutton_clicked();
    void searchResult(QNetworkReply *);
    void on_searchbutton_3_clicked(bool checked);
    void searchPlay();
    void searchDownload();
private:
    Ui::Widget *ui;
    QVector<Song *> songsVector;
    Song *song;
    QString Url_String = "http://music.163.com/api/search/get/web?csrf_token=hlpretag=&hlposttag=&s={%1}&type=1&offset=0&total=true&limit=5";
    QNetworkAccessManager * SongSearchManager,*SongDownloadManager;
};
#endif // WIDGET_H
