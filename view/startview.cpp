#include "startview.h"
#include "view/settingview.h"
#include <QDebug>
#include <QApplication>

StartView::StartView()
{
    this->setWindowTitle("开机动画");
    this->setBackgroundBrush(QBrush(QPixmap(":/img/ground.jpg")));
    this->setFixedSize(1080, 463);

    this->myscence = new QGraphicsScene;
    this->setScene(this->myscence);

    this->setSceneRect(0, 0, this->width() - 2,this->height() - 2);

    this->item1 = new StartItem(":/img/pd.png", 1);

    this->myscence->addItem(this->item1);

    this->item1->setPos(400, this->height()/2);

    this->item2 = new StartItem(":/img/js.png", 2);

    this->myscence->addItem(this->item2);

    this->item2->setPos(1000, this->height()/2);

    this->item3 = new StartItem(":/img/wd.png", 0);

    this->myscence->addItem(this->item3);

    this->item3->setPos(300, this->height()/2);

    this->timer = new QTimer();
    this->timer->start(150);

    connect(this->timer, SIGNAL(timeout()), this->myscence, SLOT(advance()));
    connect(this->item1, SIGNAL(stopTimer()), this, SLOT(stopTimerSlot()));
    connect(this->item1, SIGNAL(stopTimer()), this, SLOT(showSet()));

}

void StartView::stopTimerSlot()
{
    this->timer->stop();

}

void StartView::showSet()
{
    this->s = new SettingView();
    this->close();
    qDebug()<<"goto SettingView";
    this->s->show();
}
