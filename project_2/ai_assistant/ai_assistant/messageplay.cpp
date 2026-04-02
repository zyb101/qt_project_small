#include "messageplay.h"

MessagePlay::MessagePlay(QObject *parent) : QObject(parent)
{
    manager = new QNetworkAccessManager(this);
    player =new QMediaPlayer(this);
    connect(manager,&QNetworkAccessManager::finished,this,&MessagePlay::messagePlay);
    connect(player, &QMediaPlayer::stateChanged, this, [=](QMediaPlayer::State state)
    {
        if (state == QMediaPlayer::StoppedState) {
            emit gifStop();
            // 检查是否有等待播放的音频
            if (!playQueue.isEmpty()) {
                QString nextUrl = playQueue.dequeue();  // 取出队列第一个
                qDebug() << "播放下一个音频:" << nextUrl;
                player->setMedia(QUrl(nextUrl));
                player->setVolume(50);
                player->play();
                emit gifPlay();
            }
        }
    });
}

void MessagePlay::sendApplication(const QString &message)
{
    if(message.isEmpty())return;
    QNetworkRequest request;
    QString encodedText= QUrl::toPercentEncoding(message);
    request.setUrl(QUrl(applyurl.arg(encodedText)));
    manager->get(request);
}

void MessagePlay::messagePlay(QNetworkReply *reply)
{
    qDebug()<<__FUNCTION__<<reply->errorString();
    QByteArray data = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    QJsonObject obj = doc.object();
    if (obj["code"].toInt() == 200) {
        QString audioUrl = obj["data"].toObject()["audio_url"].toString();
        qDebug()<<"audiourl="<<audioUrl;
        if(audioUrl=="")
        {
            QNetworkRequest request;
            QString encodedText= QUrl::toPercentEncoding("抱歉，本次回复无法转成语音");
            request.setUrl(QUrl(applyurl.arg(encodedText)));
            manager->get(request);
        }
        if (player->state() == QMediaPlayer::PlayingState) {
            playQueue.enqueue(audioUrl);
            qDebug() << "播放器忙，加入队列:" << audioUrl;
        } 
        else {
            // 直接播放
            emit gifPlay();
            player->setMedia(QUrl(audioUrl));
            player->setVolume(50);
            player->play();
        }
        return;
    }
    qDebug()<<"音频url无效，无法播放";
}
