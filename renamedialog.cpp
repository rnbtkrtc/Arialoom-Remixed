#include "renamedialog.h"
#include "ui_renamedialog.h"

RenameDialog::RenameDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::RenameDialog)
{
    ui->setupUi(this);
    this->setWindowFlags(Qt::FramelessWindowHint);

}

RenameDialog::~RenameDialog()
{
    delete ui;
}

QPushButton* RenameDialog::getCancel(){
    return ui->cancel;
}

QPushButton* RenameDialog::getRename(){
    return ui->rename;
}

QLabel* RenameDialog::getError(){
    return ui->error;
}

QLineEdit* RenameDialog::getLineEdit(){
    return ui->lineEdit;
}

QString RenameDialog::getName(){
    return ui->lineEdit->text();
}


