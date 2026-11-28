#include "customtitlebar.h"
#include <QHBoxLayout>
#include <QMouseEvent>
#include <QStyle>
#include <QWindow>
#include <QApplication>

CustomTitleBarWidget::CustomTitleBarWidget(QWidget *parent)
    : QFrame(parent)
{
}

CustomTitleBarWidget::~CustomTitleBarWidget()
{
}

void CustomTitleBarWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && !window()->isMaximized()) {
        if (window()->windowHandle()){
            window()->windowHandle()->startSystemMove();
            event->accept();
        }
    }
}

