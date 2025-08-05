#ifndef STARTITEM_H
#define STARTITEM_H

#include <QObject>
#include <QGraphicsItem>
#include <QPainter>
#include <QRectF>
#include <QStyleOptionGraphicsItem>
#include <QWidget>

class StartItem:public QObject, public QGraphicsItem
{
    Q_OBJECT
public:
    StartItem(QString imgPath, int status);
    //获取图元位置坐标
    QRectF boundingRect() const;
    //改变图元坐标
    void advance(int phase);

    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = Q_NULLPTR);
private:
    QPixmap img;
    int status;

signals:
    void stopTimer();
    void doSet();
};


#endif // STARTITEM_H
