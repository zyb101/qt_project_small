#ifndef DEEPSEEK_H
#define DEEPSEEK_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTimer>
#include <QEventLoop>
#include <QList>
#include <QPointer>

class Deepseek : public QObject
{
    Q_OBJECT
public:
    explicit Deepseek(QObject *parent = nullptr);
    void send(const QString &message);
    void newMessageArray();

signals:
    void received(const QString &content);
    void errorOccurred(const QString &error);
    void finished(const QString &assistantResponse);
    void sentenceready(const QString &sentence);
private slots:
    void onReadyRead();
    void onErrorOccurred(QNetworkReply::NetworkError error);
    void onSslErrors(QNetworkReply *reply,QList<QSslError> errors);

private:
    QJsonObject createMessage(const QString &role, const QString &content);
    void sendRequest();
    QString sseBuffer;
    QString sentenceBuffer;
    bool replyFinished=false;
private:
    QNetworkAccessManager *manager;
    QJsonArray messagesArray;
    QString assistantResponse;
    QEventLoop loop;

};

#endif // DEEPSEEK_H
// deepseek.h
