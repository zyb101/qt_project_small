#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QInputDialog>
#include <QMessageBox>
#include <QDebug>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , process(new QProcess(this))
{
    ui->setupUi(this);

    connect(process, &QProcess::readyReadStandardOutput, this, &MainWindow::readOutput);
    connect(process, &QProcess::readyReadStandardError, this, &MainWindow::readOutput);
}

MainWindow::~MainWindow()
{
    delete ui;
}

/* 扫描WiFi */
void MainWindow::on_btnScan_clicked()
{
    ui->wifiList->clear();
    ui->textLog->append("< 正在扫描 WiFi...>");
    process->start("nmcli",QStringList()<<"-t"<<"-f"<<"SSID,SIGNAL,SECURITY"<<"device"<<"wifi"<<"list");
//    process->start("nmcli", {"-t", "-f", "SSID,SIGNAL", "device", "wifi", "list"});
//    process->waitForFinished();

}

/* 点击选择WiFi */
void MainWindow::on_wifiList_itemClicked(QListWidgetItem *item)
{
    QString text = item->text();
//    selectedSSID = text.section("(", 0, 0).trimmed();
    QStringList parts = text.split(":");
    QStringList part2 = parts[1].split("\t");
    selectedSSID = part2[0];
    ui->textLog->append(QString("< 已选择 WiFi >：%1").arg(selectedSSID));
    qDebug()<<"selectedSSID="<<selectedSSID;
}

/* 连接WiFi */
void MainWindow::on_btnConnect_clicked()
{
    if (selectedSSID.isEmpty()) {
        QMessageBox::warning(this, "错误", "请先选择一个 WiFi");
        return;
    }

    QString password = ui->linePassword->text().trimmed();
    if (password.isEmpty()) {
        QMessageBox::warning(this, "错误", "请输入密码");
        return;
    }

    ui->textLog->append(QString("< 正在连接 %1 ...>").arg(selectedSSID));
    password = ui->linePassword->text();
    QStringList args = {"device", "wifi", "connect", selectedSSID, "password", password};
    process->start("nmcli", args);
}

/* 输出命令结果 */
void MainWindow::readOutput()
{
//    QString out = process->readAllStandardOutput();
//    QString err = process->readAllStandardError();
//    if (!out.isEmpty()) ui->textLog->append(out.trimmed());
//    if (!err.isEmpty()) ui->textLog->append("? " + err.trimmed());
    QString output = process->readAllStandardOutput();
    qDebug()<<"output="<<output<<"line="<<__LINE__;
    if(output.contains("successfully activated",Qt::CaseInsensitive))
    {
        ui->textLog->append("< WIFI连接成功 >");
        return;
    }
    if(output.contains("successfully disconnected",Qt::CaseInsensitive))
    {
        ui->textLog->append("< WIFI已断开 >");
        return;
    }
    QStringList lines = output.split("\n", QString::SkipEmptyParts);
    for (const QString &line : lines)
    {
        QStringList parts = line.split(":");
        if (parts.size() == 3) {
            QString ssid = parts[0];
            QString signal = parts[1];
            QString security = (parts[2]=="")?"无加密方式":parts[2];
            ui->wifiList->addItem(QString("wifi名称:%1\t信号强度:%2\t加密方式:%3").arg(ssid).arg(signal).arg(security));
        }
    }
    ui->textLog->append("< 扫描完成 >");
}


void MainWindow::on_btnConnect_2_clicked()
{
    if (selectedSSID.isEmpty()) {
        QMessageBox::warning(this, "错误", "请先选择一个 WiFi");
        return;
    }
    ui->textLog->append(QString("< 正在断开连接 %1 ...>").arg(selectedSSID));
    QStringList args = {"device", "connection", "down", "id" , selectedSSID};
    process->start("nmcli", args);
}
