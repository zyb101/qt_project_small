#include "deepseek.h"
#include <QTextStream>
#include <QDebug>

// 初始化
Deepseek::Deepseek(QObject *parent)
    : QObject(parent)
{
    manager = new QNetworkAccessManager(this);

    // Qt 5 连接语法
    connect(manager, SIGNAL(sslErrors(QNetworkReply*, QList<QSslError>)),
            this, SLOT(onSslErrors(QNetworkReply*, QList<QSslError>)));

    // 初始化系统消息
    messagesArray.append(createMessage("system", "你是一个乐于助人的助手"));

    qDebug() << "Using Qt 5 network module";
}

// 发送消息
void Deepseek::send(const QString &str)
{
    messagesArray.append(createMessage("user", str));
    sendRequest();
}

// 创建消息对象
QJsonObject Deepseek::createMessage(const QString &role, const QString &content)
{
    QJsonObject message;
    message["role"] = role;
    message["content"] = content;
    return message;
}

// 发送请求
void Deepseek::sendRequest()
{
    assistantResponse.clear();
    replyFinished=false;
    QJsonObject requestObject;
    requestObject["model"] = "deepseek-ai/DeepSeek-V3.2-Exp";
    requestObject["messages"] = messagesArray;
    requestObject["stream"] = true;
    requestObject["temperature"] = 0.7;
    requestObject["max_tokens"] = 1024;

    QJsonDocument requestDoc(requestObject);
    QByteArray requestData = requestDoc.toJson();

    QString baseUrl = "https://api.siliconflow.cn/v1/chat/completions";
    QString apiKey = "sk-xhrnflrelinixzyaejzxvbjgydfumyyfaunrrddkakqblrrv"; // 建议从环境变量或配置文件读取

    QNetworkRequest request;
    request.setUrl(QUrl(baseUrl));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", ("Bearer " + apiKey).toUtf8());

    // Qt 5 可选的超时设置
    #if QT_VERSION >= QT_VERSION_CHECK(5, 15, 0)
    request.setTransferTimeout(30000); // 30秒超时
    #endif

//    disconnect(manager, &QNetworkAccessManager::finished,
//            this, &Deepseek::onReplyFinished);

//    connect(manager, &QNetworkAccessManager::finished,
//            this, &Deepseek::onReplyFinished);

    QNetworkReply *reply = manager->post(request, requestData);

    // Qt 5 连接语法
    connect(reply, SIGNAL(readyRead()), this, SLOT(onReadyRead()));
    connect(reply, SIGNAL(error(QNetworkReply::NetworkError)),
            this, SLOT(onErrorOccurred(QNetworkReply::NetworkError)));

//     超时处理 (Qt 5 兼容方式)
    QTimer *timeoutTimer = new QTimer(this);
    timeoutTimer->setSingleShot(true);
    QPointer<QNetworkReply> safeptr(reply);
    connect(timeoutTimer, &QTimer::timeout, [safeptr]() {
        qDebug()<<__FUNCTION__<<":"<<__LINE__;
        if (safeptr && safeptr->isRunning()) {
            safeptr->abort();
        }
    });
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        if(replyFinished)return;
        replyFinished=true;
        qDebug() << "[DEBUG] reply finished safely:" << reply;
        if (reply->error() == QNetworkReply::NoError) {
            if (!assistantResponse.isEmpty()) {
                messagesArray.append(createMessage("assistant", assistantResponse));
            }
            emit finished(assistantResponse);
        } else {
            emit errorOccurred(reply->errorString());
        }

          reply->deleteLater();  // ✅ 统一销毁
        });

        timeoutTimer->start(30000); // 30秒超时
}

void Deepseek::onReadyRead()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply || replyFinished || reply->isFinished()) return;
    // 读取可用字节并追加到缓冲区
    QByteArray rawData = reply->readAll();
    if (rawData.isEmpty()) return;

    sseBuffer += QString::fromUtf8(rawData);

    // 按行分割，保留最后可能不完整的一行回到 sseBuffer
    QStringList parts = sseBuffer.split('\n');
    // 如果最后一项不是以换行结束，那它就是残余，保留
    bool endsWithNewline = sseBuffer.endsWith('\n');
    if (!endsWithNewline) {
        sseBuffer = parts.takeLast(); // 残余留在 buffer
    } else {
        sseBuffer.clear();
    }


    for (const QString &rawLine : parts) {
        QString line = rawLine.trimmed();
        if (line.isEmpty()) continue;

        if (line == "data: [DONE]")
        {
            qInfo() << "[INFO] 接收到 [DONE]，结束流";
            qDebug() << "[DEBUG] reply pointer:" << reply;
            QTimer *timer=this->findChild<QTimer *>();
            timer->deleteLater();
            if (!assistantResponse.isEmpty()) {
              messagesArray.append(createMessage("assistant", assistantResponse));
            }
            emit finished(assistantResponse);  // 通知UI层完成
            assistantResponse.clear();
            replyFinished = true;  // 标记结束
            if (reply) {
                disconnect(reply, nullptr, this, nullptr);  // 断开所有连接，防止后续信号
                QTimer::singleShot(100, reply, [reply]() {
                    if (reply->isRunning()) reply->close(); // ✅ 不用 abort()
                    reply->deleteLater();                   // ✅ 延迟安全删除
                });
            }
            return;
        }
        if (!line.startsWith("data: ")) continue;

        QString jsonStr = line.mid(6).trimmed();
        if (jsonStr.isEmpty()) continue;

        QJsonParseError parseError;
        QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonStr.toUtf8(), &parseError);
        if (parseError.error != QJsonParseError::NoError) {
            // 不完整或非法 JSON：把这行拼回 buffer 等待后续数据
            sseBuffer += rawLine + '\n';
            continue;
        }

        if (jsonDoc.isNull()) continue;
        QJsonObject jsonObject = jsonDoc.object();
        if (!jsonObject.contains("choices")) continue;

        QJsonArray choicesArray = jsonObject["choices"].toArray();
        if (choicesArray.isEmpty()) continue;

        QJsonObject firstChoice = choicesArray[0].toObject();
        QJsonObject deltaObject = firstChoice["delta"].toObject();
        if (deltaObject.contains("content")) {
            QString content = deltaObject["content"].toString();
            if (!content.isEmpty()) {
                emit received(content);         // UI 层显示
                assistantResponse += content;
                sentenceBuffer +=content;
                if(sentenceBuffer.contains("。")||sentenceBuffer.contains("！")||
                        sentenceBuffer.contains("\n")||sentenceBuffer.contains("？"))
                {
                    QString sentence = sentenceBuffer.trimmed();
                    if(!sentence.isEmpty())emit sentenceready(sentence);
                    sentenceBuffer.clear();
                }
                // 拼接完整回答
                // 可选：如果 assistantResponse 太大，考虑流式写入文件或限制大小
            }
        }
    }
}
// 错误处理
void Deepseek::onErrorOccurred(QNetworkReply::NetworkError error)
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    qDebug()<<__FUNCTION__<<":"<<__LINE__;
    if (!reply || replyFinished) return;

    QString errorMsg;
    switch (error) {
    case QNetworkReply::TimeoutError:
        errorMsg = "请求超时";
        break;
    case QNetworkReply::ConnectionRefusedError:
        errorMsg = "连接被拒绝";
        break;
    case QNetworkReply::HostNotFoundError:
        errorMsg = "主机未找到";
        break;
    default:
        errorMsg = reply->errorString();
    }

    qDebug() << "网络错误:" << errorMsg;
    emit errorOccurred(errorMsg);

//    reply->deleteLater();
}

// SSL错误处理
void Deepseek::onSslErrors(QNetworkReply *reply, QList<QSslError> errors)
{
    qDebug() << "SSL错误:";
    for (const QSslError &error : errors) {
        qDebug() << " -" << error.errorString();
    }
    reply->ignoreSslErrors();
}

// 新建对话
void Deepseek::newMessageArray()
{
    messagesArray = QJsonArray();
    messagesArray.append(createMessage("system", "你是一个乐于助人的助手"));
    assistantResponse.clear();
    qDebug() << "开始新的对话";
}

