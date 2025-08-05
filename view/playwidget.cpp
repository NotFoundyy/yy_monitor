#include "playwidget.h"

playWidget::playWidget(QWidget *parent)
    : QWidget(parent)
{
    this->playStatus = false;
    this->startStatus = false;
    this->playthread = nullptr;
    this->setFixedSize(1000, 500);
    this->init_control();
}

playWidget::~playWidget()
{

}

void playWidget::init_control()
{
    this->showlabel = new QLabel(this);
    this->showlabel->setMinimumSize(800,368);
    this->showlabel->setStyleSheet("background-color:pink");
    this->showlabel->move(50, 0);

    this->startBtn = new QPushButton("start", this);
    this->startBtn->move(50, 380);
    this->backBtn = new QPushButton("返回", this);
    this->backBtn->move(150, 380);

    this->speedBox = new QComboBox(this);
    this->speedBox->addItem("1.0x");
    this->speedBox->addItem("2.0x");
    this->speedBox->addItem("0.5x");
    this->speedBox->move(250, 380);
    connect(this->startBtn, SIGNAL(clicked()), this, SLOT(playSlot()));
    connect(this->backBtn, SIGNAL(clicked()), this, SLOT(backSlot()));
    connect(this->speedBox, SIGNAL(currentIndexChanged(int)), this, SLOT(changeSpeed(int)));
}

void playWidget::reciveImg(QImage img)
{
    if(!img.isNull()){
        this->img = img;
        update();
    }
}

void playWidget::playSlot()
{
    if(this->playStatus == false){
        if(this->startStatus == false){
            this->playthread = new PlayThread("../filein/1.avi");
            qDebug() << "打开视频";
            connect(this->playthread, SIGNAL(sendImg(QImage)), this, SLOT(reciveImg(QImage)));
            this->playthread->start();
            this->startStatus = true;
        }
        this->playStatus = true;
        this->playthread->playStatus = true;
        this->startBtn->setText("暂停");
    }else{
        this->playthread->playStatus = false;
        this->playStatus = false;           //控制按钮文字/图片
        this->startBtn->setText("播放");
    }
}

void playWidget::backSlot()
{
    if(this->playthread){
        this->playthread->requestInterruption();
        this->playthread->terminate();
        disconnect(this->playthread, SIGNAL(sendImg(QImage)),
                   this, SLOT(reciveImg(QImage)));
        delete this->playthread;
        this->playthread = nullptr;

        this->startStatus = false;
        this->playStatus = false;
        qDebug() << "线程终结";
    }
}

void playWidget::changeSpeed(int index)
{
    if(index == 0){
        this->playthread->speed = 40;
    }else if(index == 1){
        this->playthread->speed = 20;
    }else if(index == 2){
        this->playthread->speed = 80;
    }
}

void playWidget::paintEvent(QPaintEvent *event)
{
    if(!this->img.isNull()){
        this->showlabel->setPixmap(QPixmap::fromImage(this->img).scaled(this->showlabel->size()));
    }
}
