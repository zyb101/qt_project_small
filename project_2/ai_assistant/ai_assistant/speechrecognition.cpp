#include "speechrecognition.h"
#include "speechrecognition.h"
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <linux/ioctl.h>
SpeechRecognition::SpeechRecognition(QObject *parent) : QObject(parent)
{
    timer = new QTimer();
    manager = new QNetworkAccessManager(this);
    initAudioRecord();
    timer->setInterval(200);
//    initKeyRead();
    connect(timer,&QTimer::timeout,this,&SpeechRecognition::startRecord);
    connect(this,&SpeechRecognition::RecordFinished,this,&SpeechRecognition::sendAvi);
    connect(manager,&QNetworkAccessManager::finished,this,&SpeechRecognition::getSpeechResult);
    connect(m_audioRecorder,&QAudioRecorder::stateChanged,this,[=](QMediaRecorder::State state)
    {
        if(state==QMediaRecorder::StoppedState)
            emit RecordFinished();
    });
}


SpeechRecognition::~SpeechRecognition()
{

}
void SpeechRecognition::initAudioRecord()
{
    m_audioRecorder = new QAudioRecorder(this);
    /* 扫描本地声卡设备 */
    devicesVar.append(QVariant(QString()));
    for (auto &device: m_audioRecorder->audioInputs()) {
        devicesVar.append(QVariant(device));
        qDebug()<<"本地声卡设备："<<device<<endl;
    }

    /* 音频编码 */
    codecsVar.append(QVariant(QString()));
    for (auto &codecName: m_audioRecorder->supportedAudioCodecs()) {
        codecsVar.append(QVariant(codecName));
        qDebug()<<"音频编码："<<codecName<<endl;
    }

    /* 容器/支持的格式 */
    containersVar.append(QVariant(QString()));
    for (auto &containerName: m_audioRecorder->supportedContainers()) {
        containersVar.append(QVariant(containerName));
        qDebug()<<"支持的格式："<<containerName<<endl;
    }

    /* 采样率 */
    sampleRateVar.append(QVariant(0));
    sampleRateVar.append(QVariant(8000));
    sampleRateVar.append(QVariant(16000));
    for (int sampleRate: m_audioRecorder->supportedAudioSampleRates()) {
        sampleRateVar.append(QVariant(sampleRate));
        qDebug()<<"采样率："<<sampleRate<<endl;
    }

    /* 通道 */
    channelsVar.append(QVariant(-1));
    channelsVar.append(QVariant(1));
    channelsVar.append(QVariant(2));
    channelsVar.append(QVariant(4));

    /* 质量 */
    qualityVar.append(QVariant(int(QMultimedia::LowQuality)));
    qualityVar.append(QVariant(int(QMultimedia::NormalQuality)));
    qualityVar.append(QVariant(int(QMultimedia::HighQuality)));

    /* 比特率 */
    bitratesVar.append(QVariant(0));
    bitratesVar.append(QVariant(32000));
    bitratesVar.append(QVariant(64000));
    bitratesVar.append(QVariant(96000));
    bitratesVar.append(QVariant(128000));
}


/* 开启录音  */
void SpeechRecognition::startRecord()
{
    timer->stop();
    qDebug()<<"start record";
    m_audioRecorder->setAudioInput(devicesVar.at(0).toString());
    QAudioEncoderSettings settings;
    settings.setCodec(codecsVar.at(0).toString());
    settings.setSampleRate(16000);
    settings.setBitRate(0);
    settings.setChannelCount(1);
    settings.setQuality(QMultimedia::HighQuality);
    /* 以恒定的质量录制，可选恒定的比特率 */
    settings.setEncodingMode(QMultimedia::ConstantQualityEncoding);
//    QString container = containersVar.at(20).toString();
//  m_audioRecorder->setEncodingSettings(settings,QVideoEncoderSettings(),container);
    m_audioRecorder->setEncodingSettings(settings,QVideoEncoderSettings(),"audio/x-wav");
    m_audioRecorder->setOutputLocation(QUrl::fromLocalFile(tr("./record.wav")));
    m_audioRecorder->record();
}


void SpeechRecognition::sendAvi()
{
    QFile file("./record.wav");
    qDebug()<<file.exists();
    qDebug()<<file.isReadable();
    if(!file.open(QIODevice::ReadOnly))
    {
        qDebug()<<"无法打开文件";
        return ;
    }
    QNetworkRequest request;
    request.setUrl(QUrl::fromUserInput("http://vop.baidu.com/server_api"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    QByteArray fileData = file.readAll();
    file.close();
    QByteArray base64Encoded = fileData.toBase64();
    QJsonObject obj;
    obj.insert("format",QJsonValue("wav"));
    obj.insert("rate",QJsonValue(16000));
    obj.insert("channel",QJsonValue(1));
    obj.insert("cuid",QJsonValue("8CC84BD8F5E7"));
    obj.insert("token",QJsonValue("25.344f8ecb0accf6d1c0cd3aff870852b5.315360000.2077326138.282335-120608780"));
    obj.insert("speech",QJsonValue(QString(base64Encoded)));
    obj.insert("len",QJsonValue(fileData.length()));
    QByteArray byte_array = QJsonDocument(obj).toJson();
    manager->post(request,byte_array);
}
/*得到网络请求的槽函数，对得到的网络请求结果进行处理*/
void SpeechRecognition::getSpeechResult(QNetworkReply *reply)
{
//    reply->waitForReadyRead(500);
    QByteArray content = reply->readAll();
    content.remove(content.lastIndexOf('\n'),1);
    QJsonDocument doc = QJsonDocument::fromJson(content);
    if(!doc.isObject()){
        qDebug()<<"Netjson not an jsonObject!";
        return;
    }
    QJsonObject obj = doc.object();
    QJsonArray resutls = obj.value("result").toArray();
    QString AsrResult = resutls.at(0).toString();
    emit recognizefinished(AsrResult);
}

void SpeechRecognition::on_pushButton_pressed()
{
    timer->start();
}

void SpeechRecognition::on_pushButton_released()
{
    timer->stop();
    m_audioRecorder->stop();
//    emit RecordFinished();
}
