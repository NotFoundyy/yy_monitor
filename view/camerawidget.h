#ifndef CAMERAWIDGET_H
#define CAMERAWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QImage>
#include "thread/camerathread.h"
#include "control/maincontroller.h"
#include <QComboBox>

class cameraWidget : public QWidget
{
    Q_OBJECT

public:
    cameraWidget(QWidget *parent = nullptr);
    ~cameraWidget();
    void init_control();
public slots:
    void reciveImg(QImage img);
    void playSlot();
private:
    QLabel *showlabel;
    QPushButton *startBtn;
    QImage img;
    cameraThread *camerathread;
protected:
    void paintEvent(QPaintEvent *event);
};


#endif // CAMERAWIDGET_H
