
#include "settingview.h"
#include <QIcon>
#include <QPalette>
#include <QBrush>
#include <QMessageBox>
#include <QPainter>
#include <QList>
#include "sqlite3.h"
#include <QDebug>
#include <QCameraInfo>
#include <QFont>
#include <QFileDialog>
#include <QApplication>
#include "model/settingmodel.h"
#include "view/mainwidget.h"

SettingView::SettingView(QWidget *parent):QWidget (parent)
{
    this->setWindowIcon(QIcon("../img/setting.png"));
    this->setWindowTitle("设置界面");
    this->resize(700,500);
    this->m = new MainWidget();
    this->init_control();
    this->init_connect();
}

SettingView::~SettingView()
{

}

void SettingView::init_control()
{
    this->titleLabel = new QLabel("用户设置", this);
    this->titleLabel->setStyleSheet("font-size:48px;color:black;");
    this->titleLabel->setGeometry(250, 30, 200, 50);

    this->videoLabel = new QLabel("视频存储位", this);
    this->videoLabel->setStyleSheet("font-size:24px;color:black;");
    this->videoLabel->setGeometry(100, 100, 200, 50);

    this->photoLabel = new QLabel("图片存储位", this);
    this->photoLabel->setStyleSheet("font-size:24px;color:black;");
    this->photoLabel->setGeometry(100, 170, 200, 50);

    this->timeLabel = new QLabel("采集时间", this);
    this->timeLabel->setStyleSheet("font-size:24px;color:black;");
    this->timeLabel->setGeometry(100, 240, 200, 50);

    this->cameraLabel = new QLabel("摄像头配置", this);
    this->cameraLabel->setStyleSheet("font-size:24px;color:black;");
    this->cameraLabel->setGeometry(100, 310, 200, 50);

    this->videoEdit = new QLineEdit("", this);
    this->videoEdit->setPlaceholderText("请选择路径");
    this->videoEdit->setStyleSheet("width:250px;height:50px;border:none;border-radius:10px;");
    this->videoEdit->move(250, 100);

    this->photoEdit = new QLineEdit("", this);
    this->photoEdit->setPlaceholderText("请选择路径");
    this->photoEdit->setStyleSheet("width:250px;height:50px;border:none;border-radius:10px;");
    this->photoEdit->move(250, 170);

    this->timeBox = new QComboBox(this);
    this->timeBox->addItem("");
    this->timeBox->addItem("1分钟");
    this->timeBox->addItem("3分钟");
    this->timeBox->addItem("5分钟");
    this->timeBox->setStyleSheet("width:100px;height:50px;");
    this->timeBox->move(250, 240);

    this->cameraBox = new QComboBox(this);
    this->cameraBox->setStyleSheet("width:100px;height:50px;");
    this->cameraBox->addItem("null");
    QList<QCameraInfo> cameras = QCameraInfo::availableCameras();
    qDebug() << QString("总共%1个摄像头:").arg(cameras.size());
    for(int i=0;i<cameras.size();i++)
    {
        qDebug() << QString("第%1个摄像头:%2").arg(i+1).arg(cameras[i].description());
        this->cameraBox->addItem(cameras[i].description());
    }
    this->cameraBox->move(250, 310);

    this->videoBtn = new QPushButton("...", this);
    QFont font;
    font.setPixelSize(20);
    videoBtn->setFont(font);
    this->videoBtn->setStyleSheet("width:50px;height:30px;background:white;color:black;border:none;border-radius:10px;");
    this->videoBtn->move(510, 110);

    this->photoBtn = new QPushButton("...", this);
    photoBtn->setFont(font);
    this->photoBtn->setStyleSheet("width:50px;height:30px;background:white;color:black;border:none;border-radius:10px;");
    this->photoBtn->move(510, 180);

    this->okBtn = new QPushButton("确定", this);
    this->okBtn->setStyleSheet("width:120px;height:50px;background:purple;color:white;border:none;border-radius:10px;");
    this->okBtn->move(150, 380);

    this->escBtn = new QPushButton("取消", this);
    this->escBtn->setStyleSheet("width:120px;height:50px;background:purple;color:white;border:none;border-radius:10px;");
    this->escBtn->move(400, 380);
}

void SettingView::load_data()
{

}

void SettingView::init_connect()
{
    connect(videoBtn, &QPushButton::clicked, this, [&]() {
                QString folderPath = QFileDialog::getExistingDirectory(this, "视频存储路径");
                if (!folderPath.isEmpty()) {
                    videoEdit->setText(folderPath);
                }
            });

    connect(photoBtn, &QPushButton::clicked, this, [&]() {
                QString folderPath = QFileDialog::getExistingDirectory(this, "照片存储路径");
                if (!folderPath.isEmpty()) {
                    photoEdit->setText(folderPath);
                }
            });

    connect(okBtn, &QPushButton::clicked, this, &SettingView::doYes);

    connect(this->escBtn, SIGNAL(clicked()), this, SLOT(close()));

//    connect(this->m, &MainWidget::showSetting, this, &SettingView::showSelf);
    connect(this->m, SIGNAL(showSet()), this, SLOT(showSelf()));
//    connect(this->m, SIGNAL(showSet(QString)), this, SLOT(showSelf(QString)));

}

void SettingView::doClear()
{

}

void SettingView::doYes()
{
    QString video = this->videoEdit->text();
    QString photo = this->photoEdit->text();
    QString capture = this->timeBox->currentText();
    QString camera = this->cameraBox->currentText();

    if(video.trimmed().isEmpty() || photo.trimmed().isEmpty()){
        QMessageBox::warning(this, "登录界面", "路径不能为空！");
    }else {
        sqlite3* pdb = nullptr;
        int res = sqlite3_open("monitor.db", &pdb);
        qDebug()<<res<<"链接数据库成功！";
        if(res != SQLITE_OK){
             QMessageBox::warning(this, "设置", "保存设置失败！");
             return;
        }else{
            QMessageBox msgBox;
            msgBox.setIcon(QMessageBox::Question);
            msgBox.setText("是否确认保存当前设置？");
            msgBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);  // 设置标准按钮

            msgBox.setButtonText(QMessageBox::Ok, "确定");
            msgBox.setButtonText(QMessageBox::Cancel, "取消");

            int ret = msgBox.exec();
            if (ret == QMessageBox::Ok) {
                int res = SettingModel::getInstance()->insertSet(video, photo, capture, camera);
                if(res == 0){
                    MainModel::getInstance()->insertLog("更改设置");
                    QMessageBox::information(this, "设置", "保存成功！");
                    this->doMain();
                }else{
                    QMessageBox::warning(this, "设置", "保存设置失败！");
                }
            } else {
                this->show();
            }
        }
    }
}

void SettingView::doEsc()
{

}

void SettingView::showSelf()
{
    qDebug() << "show s";

    // 弹出消息框，提示用户更改设置后需要重启
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "设置已更改",
                                  "更改设置后需要重启才能生效。是否继续操作?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        this->show();  // 显示SettingView窗口
    } else {

    }
}

void SettingView::showSelf(QString)
{
    qDebug() << "show self";
    this->showSelf();
}

void SettingView::doMain()
{
    this->hide();
    this->m->show();
}

void SettingView::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.drawPixmap(this->rect(), QPixmap("../img/back.png").scaled(this->size()));
}
