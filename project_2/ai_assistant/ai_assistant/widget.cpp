#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    ui->pushButton->setCheckable(true);
    ui->label->setScaledContents(true);
    QMovie *movie =new QMovie(this);
    movie->setFileName(":/ai_gif.gif");
    ui->label->setMovie(movie);
    movie->start();
    movie->stop();
    deepseek=new Deepseek(this);
    messagepler = new MessagePlay(this);
    reconizer =new SpeechRecognition(this);
    connect(deepseek,&Deepseek::received,this,&Widget::onReceived);
    connect(deepseek,&Deepseek::finished,this,&Widget::onReceiveFinished);
    connect(deepseek,&Deepseek::errorOccurred,this,&Widget::onReceiveError);
    connect(deepseek,&Deepseek::sentenceready,messagepler,&MessagePlay::sendApplication);
    connect(messagepler,&MessagePlay::gifPlay,this,[=]()
    {
        movie->start();
    });
    connect(messagepler,&MessagePlay::gifStop,this,[=]()
    {
        movie->stop();
    });
    connect(ui->pushButton_2,&QPushButton::pressed,reconizer,&SpeechRecognition::on_pushButton_pressed);
    connect(ui->pushButton_2,&QPushButton::released,reconizer,&SpeechRecognition::on_pushButton_released);
    connect(reconizer,&SpeechRecognition::recognizefinished,this,[=](const QString &AsrResult)
    {
        ui->textEdit->setText(QString("本次语音识别的结果为:")+AsrResult);
        QString question = AsrResult.trimmed();
        if(question.isEmpty())return;
        ui->pushButton->setChecked(true);
        ui->pushButton->setEnabled(false);
        ui->textBrowser->append(QString("你：%1").arg(question));
        ui->textEdit->clear();
        deepseek->send(question);
        ui->textBrowser->append("助手：");

    });
}

Widget::~Widget()
{
    delete ui;
}

void Widget::onReceived(const QString &content)
{
    ui->textBrowser->moveCursor(QTextCursor::End);
    ui->textBrowser->insertPlainText(content);
    ui->textBrowser->ensureCursorVisible();
}

void Widget::onReceiveFinished(const QString &response)
{
    ui->textBrowser->append("----**回复完成**----\n");
    ui->pushButton->setChecked(false);
    ui->pushButton->setEnabled(true);
}

void Widget::onReceiveError(const QString &error)
{
    ui->textBrowser->append(QString("----**错误:%1**----\n").arg(error));
}

void Widget::on_pushButton_clicked()
{
    QString question = ui->textEdit->toPlainText().trimmed();
    if(question.isEmpty())return;
    ui->pushButton->setChecked(true);
    ui->pushButton->setEnabled(false);
    ui->textBrowser->append(QString("你：%1").arg(question));
    ui->textEdit->clear();
    deepseek->send(question);
    ui->textBrowser->append("助手：");
}
