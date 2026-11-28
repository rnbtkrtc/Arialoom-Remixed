#ifndef CUSTOMTITLEBARWIDGET_H
#define CUSTOMTITLEBARWIDGET_H

#include <QWidget>
#include <QFrame>

class CustomTitleBarWidget : public QFrame
{
    Q_OBJECT

public:
    explicit CustomTitleBarWidget(QWidget *parent = nullptr);
    ~CustomTitleBarWidget();

protected:
    void mousePressEvent(QMouseEvent *event) override;

private:
};

#endif // CUSTOMTITLEBARWIDGET_H
