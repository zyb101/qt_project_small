#include "widget.h"

#include <QApplication>
#include <QSqlError>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QDebug>
int main(int argc, char *argv[])
{
    qRegisterMetaType<cv::Mat>("cv::Mat");
    qRegisterMetaType<cv::Mat>("cv::Mat&");
    qRegisterMetaType<int64_t>("int64_t");
    QSqlDatabase db;
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("data.db");
    if(!db.open())
    {
        qDebug()<<db.lastError().text();
        return -1;
    }
    QString employtable=R"(create table if not exists employee(
                        employeeID integer primary key autoincrement,
                        name varchar(256),
                        sex varchar(32),
                        address text,
                        phone text,
                        faceID integer unique,
                        headfile text
                      )
                  )";
//    qDebug()<<"line1=="<<__LINE__;
    QSqlQuery query;
    QString checktable=R"(create table if not exists checktable(
                        checkID integer primary key autoincrement,
                        name varchar(256),
                        checktime TimeStamp NOT NULL DEFAULT(datetime('now','localtime'))
                      )
                  )";
//    qDebug()<<"line2=="<<__LINE__;
    if(!query.exec(employtable))
    {
        qDebug()<<query.lastError().text();
        return -1;
    }
//    qDebug()<<"line3=="<<__LINE__;
    if(!query.exec(checktable))
    {
        qDebug()<<query.lastError().text();
        return -1;
    }
//    qDebug()<<"line4=="<<__LINE__;
    QApplication a(argc, argv);
    Widget w;
    w.show();
    return a.exec();
}
