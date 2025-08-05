#include "startitem.h"
#include "view/settingview.h"
StartItem::StartItem(QString imgPath, int status)
{
    this->img.load(imgPath);
    this->status = status;
}

QRectF StartItem::boundingRect() const
{
    return QRectF(-this->img.width()/2, -this->img.height()/2,
                  this->img.width(), this->img.height());
}

void StartItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    painter->drawPixmap(-this->img.width()/2, -this->img.height()/2,
                        this->img.width(), this->img.height(),this->img);
}

void StartItem::advance(int phase)
{
    if(this->status == 1){
        if(this->collidingItems().size() > 0){
            this->status = 0;
            emit stopTimer();
            return;
        }
        this->setPos(mapToScene(5, 0));
    }
    if(this->status == 2){
        if(this->collidingItems().size() > 0){
            this->status = 0;
            emit stopTimer();
            return;
        }
        this->setPos(mapToScene(-5, 0));
    }
}
