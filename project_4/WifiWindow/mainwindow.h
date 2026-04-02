#ifndef MainWindow_H
#define MainWindow_H

#include <QMainWindow>
#include <QProcess>
#include <QListWidgetItem>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnScan_clicked();
    void on_wifiList_itemClicked(QListWidgetItem *item);
    void on_btnConnect_clicked();
    void readOutput();
    void on_btnConnect_2_clicked();

private:
    Ui::MainWindow *ui;
    QProcess *process;
    QString selectedSSID;
};

#endif // MainWindow_H
