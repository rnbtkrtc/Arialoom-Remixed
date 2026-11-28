#ifndef RESIZEDETECTOR_H
#define RESIZEDETECTOR_H

#include <QObject>
#include <QWidget>
#include <QTimer>

class ResizeDetector : public QObject
{
    Q_OBJECT
public:
    explicit ResizeDetector(QObject *parent = nullptr);
    ~ResizeDetector();

signals:
    void resizingStarted();
    void resizing();
    void resizingStopped();

private slots:
    void onResizeTimeout();

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

private:
    QTimer *timer;
};



#endif // RESIZEDETECTOR_H
