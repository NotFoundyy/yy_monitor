#ifndef PLAYWIDGET_H
#define PLAYWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QImage>
#include "thread/playthread.h"
#include <QComboBox>

class playWidget : public QWidget
{
    Q_OBJECT

public:
    playWidget(QWidget *parent = 0);
    ~playWidget();
    void init_control();
public slots:
    void reciveImg(QImage img);
    void playSlot();
    void backSlot();
    void changeSpeed(int index);
private:
    QLabel *showlabel;
    QPushButton *startBtn, *backBtn;
    QImage img;
    bool playStatus;
    bool startStatus;
    PlayThread *playthread;
    QComboBox *speedBox;
protected:
    void paintEvent(QPaintEvent *event);
};

#endif // PLAYWIDGET_H
