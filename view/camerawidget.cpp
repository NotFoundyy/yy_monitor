#include "camerawidget.h"

cameraWidget::cameraWidget(QWidget *parent)
    : QWidget(parent)
{
    this->camerathread = nullptr;
    this->setFixedSize(1000, 500);
    this->init_control();
}

cameraWidget::~cameraWidget()
{

}

void cameraWidget::init_control()
{
    this->showlabel = new QLabel(this);
    this->showlabel->setMinimumSize(800,368);
    this->showlabel->setStyleSheet("background-color:pink");
    this->showlabel->move(50, 0);

    this->startBtn = new QPushButton("打开摄像头", this);
    this->startBtn->move(100, 380);

    connect(this->startBtn, SIGNAL(clicked()), this, SLOT(playSlot()));
}

void cameraWidget::reciveImg(QImage img)
{
    if(img.isNull()){
        qDebug() << "接收到空图像";
    } else {
//        qDebug() << "接收到图像, 宽：" << img.width() << " 高：" << img.height();
        this->img = img;
        update();  // 更新显示
    }
}

void cameraWidget::playSlot()
{
    this->camerathread = new cameraThread(MainController::getInstence()->printCamera());
    qDebug() << "打开摄像头";
    connect(this->camerathread, SIGNAL(sendImg(QImage)), this, SLOT(reciveImg(QImage)));
    this->camerathread->start();
}

void cameraWidget::paintEvent(QPaintEvent *event)
{
    if(!this->img.isNull()){
        this->showlabel->setPixmap(QPixmap::fromImage(this->img).scaled(this->showlabel->size()));
    }
}

