#include "playbackwidget.h"
#include <QApplication>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QListWidget>
#include <QStackedWidget>
#include <QTimer>
#include <QDateTime>
#include <QPixmap>
#include <QIcon>
#include <QDebug>
#include <QPainter>
#include <synchapi.h>
#include <QMessageBox>

PlayBackWidget::PlayBackWidget(QWidget *parent) : QWidget(parent)
{
    // 设置窗口最小和最大尺寸
    QWidget::setMinimumSize(800, 500);
    QWidget::setMaximumSize(800, 500);

    this->setWindowIcon(QIcon(":/img/icon.png"));
    this->setWindowTitle("智能安防系统");
    this->resize(800, 500);

    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // 顶部布局
    QHBoxLayout *topLayout = new QHBoxLayout();
    this->logoLabel = new QLabel(this);
    logoLabel->setPixmap(QPixmap(":/img/logo.png").scaled(50, 50));
    this->systemNameLabel = new QLabel("智能安防系统", this);
    systemNameLabel->setStyleSheet("font-size:24px;color:black;");

    this->monitorBtn = new QPushButton("监控模式", this);
    this->playbackBtn = new QPushButton("回放模式", this);
    this->logBtn = new QPushButton("日志", this);
    this->settingsBtn = new QPushButton("系统设置", this);
    this->profileBtn = new QPushButton("个人中心", this);

    this->nameLabel = new QLabel("未登录", this);
    nameLabel->setStyleSheet("font-size:18px;");

    QLabel *timeLabel = new QLabel(this);
    timeLabel->setStyleSheet("font-size:18px;");
    updateTime(timeLabel);  // 初始更新时间

    // 时间更新定时器
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, [this, timeLabel]() {
        updateTime(timeLabel);
    });
    timer->start(1000);  // 每秒更新时间

    topLayout->addWidget(logoLabel);
    topLayout->addWidget(systemNameLabel);
    topLayout->addWidget(monitorBtn);
    topLayout->addWidget(playbackBtn);
    topLayout->addWidget(logBtn);
    topLayout->addWidget(settingsBtn);
    topLayout->addWidget(profileBtn);
    topLayout->addStretch();
    topLayout->addWidget(nameLabel);
    topLayout->addWidget(timeLabel);

    // 添加顶部布局到主布局中
    mainLayout->addLayout(topLayout);

    // 创建堆栈布局（替代原来的中间区域）
    stackedWidget = new QStackedWidget(this);

    // 创建各个界面
    QWidget *monitorWidget = new QWidget(this);
    QHBoxLayout *monitorLayout = new QHBoxLayout(monitorWidget);

    // 创建左侧的布局，包含上下两个部分
    QVBoxLayout *leftLayout = new QVBoxLayout();

    // 上部布局：添加 QLabel 列表
    QListWidget *deviceListWidget = new QListWidget(this);
    deviceListWidget->addItem("camera_name");

    // 下部布局：添加按钮
    QPushButton *button1 = new QPushButton(this);
    button1->setIcon(QIcon(":/img/one.png"));
    button1->setIconSize(QSize(40, 40));
    button1->setFixedSize(40, 40);
    QPushButton *button2 = new QPushButton(this);
    button2->setIcon(QIcon(":/img/four.png"));
    button2->setIconSize(QSize(40, 40));
    button2->setFixedSize(40, 40);
    this->takePhotoBtn = new QPushButton("拍照", this);
    this->takePhotoBtn->setFixedSize(160, 50);

    // 添加按钮到下部布局
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(button1);
    buttonLayout->addWidget(button2);

    // 创建垂直布局，将 deviceListWidget 和 buttonLayout 放入其中
    QVBoxLayout *deviceLayout = new QVBoxLayout();
    deviceLayout->addWidget(deviceListWidget);
    deviceLayout->addLayout(buttonLayout);  // 将水平布局放入垂直布局
    deviceLayout->addWidget(this->takePhotoBtn);

    // 设置左边布局比例为 7:3
    deviceLayout->setStretch(0, 7);  // 上部部分占 7 的比例
    deviceLayout->setStretch(1, 3);  // 下部部分占 3 的比例

    // 将左边的主布局添加到 monitorLayout 中
    monitorLayout->addLayout(deviceLayout, 1);  // 保持原来比例为 2，左侧布局为 2

    // 右侧布局（四个视频通道）
    QGridLayout *rightLayout = new QGridLayout();
    QWidget *videoWidget1 = new QWidget(monitorWidget);  // 视频窗口1
    QWidget *videoWidget2 = new QWidget(monitorWidget);  // 视频窗口2
    QWidget *videoWidget3 = new QWidget(monitorWidget);  // 视频窗口3
    QWidget *videoWidget4 = new QWidget(monitorWidget);  // 视频窗口4

    // 设置每个视频窗口的背景色（仅示意）
    videoWidget1->setStyleSheet("background-color: black;");
    videoWidget2->setStyleSheet("background-color: black;");
    videoWidget3->setStyleSheet("background-color: black;");
    videoWidget4->setStyleSheet("background-color: black;");

    // 添加四个视频窗口到网格布局
    rightLayout->addWidget(videoWidget1, 0, 0);  // 第一行第一列
    rightLayout->addWidget(videoWidget2, 0, 1);  // 第一行第二列
    rightLayout->addWidget(videoWidget3, 1, 0);  // 第二行第一列
    rightLayout->addWidget(videoWidget4, 1, 1);  // 第二行第二列

    // 将左右布局添加到主布局中，设置比例为 2:8
    monitorLayout->addLayout(leftLayout, 1);  // 左侧比例为2
    monitorLayout->addLayout(rightLayout, 10); // 右侧比例为8

    // 设置监控模式的布局
    monitorWidget->setLayout(monitorLayout);

    QWidget *playbackWidget = new QWidget(this);
    QVBoxLayout *playbackLayout = new QVBoxLayout(playbackWidget);
    playbackLayout->addWidget(new QLabel("回放模式界面", playbackWidget));
    playbackWidget->setStyleSheet("background-color: lightblue;");

    QWidget *logWidget = new QWidget(this);
    QVBoxLayout *logLayout = new QVBoxLayout(logWidget);
    logLayout->addWidget(new QLabel("日志界面", logWidget));
    logWidget->setStyleSheet("background-color: lightgreen;");

    QWidget *settingsWidget = new QWidget(this);
    QVBoxLayout *settingsLayout = new QVBoxLayout(settingsWidget);
    settingsLayout->addWidget(new QLabel("系统设置界面", settingsWidget));
    settingsWidget->setStyleSheet("background-color: lightyellow;");

    QWidget *profileWidget = new QWidget(this);
    QVBoxLayout *profileLayout = new QVBoxLayout(profileWidget);
    profileLayout->addWidget(new QLabel("个人中心界面", profileWidget));
    profileWidget->setStyleSheet("background-color: lightcoral;");

    // 将界面添加到堆栈布局中
    stackedWidget->addWidget(monitorWidget);
    stackedWidget->addWidget(playbackWidget);
    stackedWidget->addWidget(logWidget);
    stackedWidget->addWidget(settingsWidget);
    stackedWidget->addWidget(profileWidget);

    // 将堆栈布局添加到主布局
    mainLayout->addWidget(stackedWidget);

    // 设置主布局
    this->setLayout(mainLayout);

    // 设置拉伸因子，顶部布局为2，堆栈布局为8
    mainLayout->setStretch(0, 1);  // 顶部布局的比例为2
    mainLayout->setStretch(1, 8);  // 堆栈布局的比例为8

    // 连接按钮的点击事件，切换堆栈中的页面
    connect(monitorBtn, &QPushButton::clicked, [this]() {
        stackedWidget->setCurrentIndex(0);  // 显示监控模式
    });

    connect(playbackBtn, &QPushButton::clicked, [this]() {
        stackedWidget->setCurrentIndex(1);  // 显示回放模式
    });

    connect(logBtn, &QPushButton::clicked, [this]() {
        stackedWidget->setCurrentIndex(2);  // 显示日志
    });

    connect(settingsBtn, &QPushButton::clicked, [this]() {
        stackedWidget->setCurrentIndex(3);  // 显示系统设置
    });

    connect(profileBtn, &QPushButton::clicked, [this]() {
        stackedWidget->setCurrentIndex(4);  // 显示个人中心
    });
}



PlayBackWidget::~PlayBackWidget()
{

}

void PlayBackWidget::init_connect()
{

}

void PlayBackWidget::updateTime(QLabel *label)
{
    QString currentTime = QDateTime::currentDateTime().toString("yyyy-MM-dd") + "\n" +
                              QDateTime::currentDateTime().toString(" HH:mm:ss");
    label->setText(currentTime);
}
