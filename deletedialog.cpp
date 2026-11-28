#include "deletedialog.h"
#include "ui_deletedialog.h"

DeleteDialog::DeleteDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DeleteDialog)
{
    ui->setupUi(this);
    this->setWindowFlag(Qt::FramelessWindowHint);
}

DeleteDialog::~DeleteDialog()
{
    delete ui;
}

QPushButton* DeleteDialog::getCancel(){
    return ui->cancelButton;
}

QPushButton* DeleteDialog::getDelete(){
    return ui->deleteButton;
}

void DeleteDialog::setText(QString text){
    ui->label->setText(text);
}
