#ifndef QUERY_H
#define QUERY_H
#include <QWidget>
#include <QTabBar>
#include <QSqlTableModel>
#include <QDebug>
#include <QDialog>
#include <QSqlQuery>
#include <QPushButton>
namespace Ui {
class Query;
}

class Query : public QWidget
{
    Q_OBJECT

public:
    explicit Query(QWidget *parent = nullptr);
    ~Query();
    QSqlTableModel *model;
    QDialog *dialog;
    QPushButton *yes,*no;

private slots:


    void on_checkbutton_clicked();

    void on_employeebutton_clicked();

    void on_query_clicked();

    void on_pushButton_clicked();

private:
    void dialogInit();
    Ui::Query *ui;
};

#endif // QUERY_H
