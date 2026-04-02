#ifndef REGISTER_H
#define REGISTER_H

#include <QWidget>
#include <QDate>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect.hpp>
#include <opencv2/highgui.hpp>
#include <QFileDialog>
#include <QSqlTableModel>
#include <QSqlRecord>
#include <QDebug>
#include <QPixmap>
#include <QTimer>
#include <QMessageBox>
#include "faceclassify.h"
namespace Ui {
class Register;
}

namespace name {
   class cv;
}
class Register : public QWidget
{
    Q_OBJECT

public:
    explicit Register(QWidget *parent = nullptr);
    ~Register();
    cv::VideoCapture *capture;
    QTimer *timer;
    cv::Mat img;
    QSqlTableModel *model;

private slots:
    void on_reset_clicked();
    void cameraProcess();
    void on_opencamera_clicked();

    void on_takephoto_clicked();

    void on_regist_clicked();

    void on_selectfromdir_clicked();

private:
    Ui::Register *ui;
};

#endif // REGISTER_H
