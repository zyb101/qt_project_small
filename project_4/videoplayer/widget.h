#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QVideoWidget>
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
#include <QMouseEvent>
#include <QString>
QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

typedef struct VideoInfo
{
    QString filename;
    QString filepath;
}VideoInfo;

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    QMediaPlayer *videoplayer;
    QMediaPlaylist *videoplaylist;
    QVector<VideoInfo> videoInfoList;
    QVideoWidget *playwidget;
    void init();
    void scanVideo();
    void mousePressEvent(QMouseEvent *);
    bool visiable;

private slots:
    void on_btn_screen_clicked(bool checked);

    void on_btn_play_clicked();

    void on_btn_next_clicked();
    void videoplayerStateChanged();
    void videoplaylistCurrentIndexChanged(int);
    void playlistCurrentRowChanged(int);
    void on_btn_volume_down_clicked();
    void videoplayerDurationChanged(qint64);
    void videoplayerPositionChanged(qint64);
    void sliderplayReleased();
    void slidervolumeReleased();
    void on_btn_volume_up_clicked();

private:
    Ui::Widget *ui;
};
#endif // WIDGET_H
