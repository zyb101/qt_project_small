#ifndef SPEECHRECOGNITION_H
#define SPEECHRECOGNITION_H

#include <QWidget>
#include <QThread>
#include <QAudioRecorder>
#include <QAudioProbe>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QNetworkAccessManager>
#include <QDate>
#include <QTime>
#include <QUrl>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <signal.h>
#include <QTimer>

class SpeechRecognition : public QObject
{
    Q_OBJECT
signals:
    void MessageFromAsrThread(QString str);
    void RecordFinished();
    void recognizefinished(const QString &AsrResult);
public slots:
    void on_pushButton_pressed();

    void on_pushButton_released();
private slots:
//    void timer_timerout();
    void getSpeechResult(QNetworkReply *reply);
    void sendAvi();
private:
    QAudioRecorder *m_audioRecorder = nullptr;
    QNetworkAccessManager *manager;
    QTimer *timer;
    int hasRecord = 0;
    QList<QVariant>devicesVar;
    QList<QVariant>codecsVar;
    QList<QVariant>containersVar;
    QList<QVariant>sampleRateVar;
    QList<QVariant>channelsVar;
    QList<QVariant>qualityVar;
    QList<QVariant>bitratesVar;
public:
    SpeechRecognition(QObject *parent = nullptr);
    ~SpeechRecognition();

    void initAudioRecord();
    void initAsyncHandle();
    void startRecord();
    void stopRecord();
};
#endif // SPEECHRECOGNITION_H
