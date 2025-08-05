#ifndef STARTVIEW_H
#define STARTVIEW_H

#include <QObject>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QBrush>
#include <QPixmap>
#include "control/startitem.h"
#include "view/settingview.h"
#include <QTimer>

class StartView: public QGraphicsView
{
    Q_OBJECT
public:
    StartView();
private:
    QGraphicsScene *myscence;
    StartItem *item1, *item2, *item3;
    QTimer *timer;
    SettingView *s;

signals:
    void doSet();

public slots:
    void stopTimerSlot();
    void showSet();
};

#endif // STARTVIEW_H
