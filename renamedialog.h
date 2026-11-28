#ifndef RENAMEDIALOG_H
#define RENAMEDIALOG_H

#include "qlineedit.h"
#include <QDialog>
#include <QLabel>

using namespace std;

namespace Ui {
class RenameDialog;
}

class RenameDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RenameDialog(QWidget *parent = nullptr);
    ~RenameDialog();
    QPushButton* getCancel();
    QPushButton* getRename();
    QLabel* getError();
    QLineEdit* getLineEdit();
    QString getName();

private:
    Ui::RenameDialog *ui;
};

#endif // RENAMEDIALOG_H
