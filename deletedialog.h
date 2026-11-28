#ifndef DELETEDIALOG_H
#define DELETEDIALOG_H

#include <QDialog>

namespace Ui {
class DeleteDialog;
}

class DeleteDialog : public QDialog
{
    Q_OBJECT

public:
    explicit DeleteDialog(QWidget *parent = nullptr);
    ~DeleteDialog();
    QPushButton* getCancel();
    QPushButton* getDelete();
    void setText(QString text);

private:
    Ui::DeleteDialog *ui;
};

#endif // DELETEDIALOG_H
