#include "query.h"
#include "ui_query.h"

Query::Query(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Query)
{
    ui->setupUi(this);
    dialogInit();
    model= new QSqlTableModel(this);
    model->setEditStrategy(QSqlTableModel::OnRowChange);
    connect(yes,&QPushButton::clicked,this,[=](){
        QSqlQuery query;
        QString whichtable = (ui->checkbutton->isChecked())?"checktable":"employee";
        query.exec(QString("DELETE FROM %1").arg(whichtable));
        dialog->close();
    });
    connect(no,&QPushButton::clicked,this,[=](){
        dialog->close();
    });
}


Query::~Query()
{
    delete ui;
}

void Query::on_checkbutton_clicked()
{
    model->setTable("checktable");
}

void Query::on_employeebutton_clicked()
{
    model->setTable("employee");
}

void Query::on_query_clicked()
{
    if(ui->filter->currentText()=="男")
        model->setFilter("sex='男'");
    if(ui->filter->currentText()=="女")
        model->setFilter("sex='女'");
    if(ui->filter_2->currentIndex()==1)
    {
        model->setSort(0,Qt::DescendingOrder);
    }
    qDebug()<<"ui->filter->currentText()"<<ui->filter->currentText()
           <<"ui->filter2->currentText()"<<ui->filter_2->currentText();
    model->select();
    ui->table->setModel(model);
}

void Query::on_pushButton_clicked()
{
    dialog->show();
}

void Query::dialogInit()
{
    dialog = new QDialog(this);
    dialog->setGeometry(QRect(480,330,160,40));
    dialog->setWindowTitle("是否确认清空?");
    dialog->setModal(true);
    yes=new QPushButton(dialog);
    no=new QPushButton(dialog);
    yes->setText("yes");
    no->setText("no");
    yes->setGeometry(QRect(0,0,70,40));
    no->setGeometry(QRect(90,0,70,40));
    yes->setFocusPolicy(Qt::NoFocus);
    no->setFocusPolicy(Qt::NoFocus);
}
