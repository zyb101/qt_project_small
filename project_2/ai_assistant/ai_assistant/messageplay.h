#ifndef MESSAGEPLAY_H
#define MESSAGEPLAY_H
#include <QQueue>
#include <QObject>
#include <deepseek.h>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QMediaPlayer>
class MessagePlay : public QObject
{
    Q_OBJECT
public:
    explicit MessagePlay(QObject *parent = nullptr);
    QString applyurl="https://api.cenguigui.cn/api/speech/AiChat/?module=audio&text=%1&voice=曼波";
signals:
    void gifPlay();
    void gifStop();
public slots:
    void sendApplication(const QString &);
    void messagePlay(QNetworkReply *);
private:
    QNetworkAccessManager *manager;
    QMediaPlayer *player;
    QQueue<QString> playQueue;
};

#endif // MESSAGEPLAY_H
