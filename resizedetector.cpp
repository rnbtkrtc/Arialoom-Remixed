#include "resizedetector.h"
#include <QEvent>

ResizeDetector::ResizeDetector(QObject *parent)
    : QObject{parent}{
    timer = new QTimer(this);
    timer->setSingleShot(true);
    connect(timer,&QTimer::timeout,this,&ResizeDetector::onResizeTimeout);
}

ResizeDetector::~ResizeDetector(){
    delete timer;
}

bool ResizeDetector::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::Resize) {
        if (!timer->isActive()) {
            emit resizingStarted();
        }
        emit resizing();
        timer->start(20);
        return false;
        }
    else{
        return QObject::eventFilter(obj, event);
    }
}

void ResizeDetector::onResizeTimeout()
{
    emit resizingStopped();
}
