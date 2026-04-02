#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QMovie>
#include <deepseek.h>
#include <messageplay.h>
#include <speechrecognition.h>
QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
private:
    Ui::Widget *ui;
    Deepseek *deepseek;
    MessagePlay *messagepler;
    SpeechRecognition *reconizer;
private slots:
    void onReceived(const QString &content);
    void onReceiveFinished(const QString &response);
    void onReceiveError(const QString &error);
    void on_pushButton_clicked();
};
#endif // WIDGET_H
