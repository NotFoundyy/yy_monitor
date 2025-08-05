#include "mainwidget.h"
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
#include <QDateTimeEdit>
#include <QCalendarWidget>
#include <QTableView>
#include <QVideoWidget>
#include <QMediaPlayer>
#include <QStandardItemModel>
#include <QScrollArea>
#include <QScrollBar>
#include <QFileInfo>
#include <QDateEdit>
#include <QGridLayout>
#include "sqlite3.h"
#include "control/maincontroller.h"
#include "camerawidget.h"
#include <QHeaderView>
MainWidget::MainWidget(QWidget *parent)
    : QWidget(parent), isSingleView(false), currentPage(0), itemsPerPage(5)// 默认显示四通道
{
    this->l = new LoginWidget();

    this->playStatus = false;
    this->startStatus = false;

    QWidget::setMinimumSize(800, 500);
    QWidget::setMaximumSize(800, 500);

    this->setWindowIcon(QIcon(":/img/icon.png"));
    this->setWindowTitle("智能安防系统");
    this->resize(800,500);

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

    // 创建监控界面
    QWidget *monitorWidget = new QWidget(this);
    QHBoxLayout *monitorLayout = new QHBoxLayout(monitorWidget);

    // 创建左侧的布局，包含上下两个部分
    QVBoxLayout *leftLayout = new QVBoxLayout();

    // 上部布局：添加 QLabel 列表
    QListWidget *deviceListWidget = new QListWidget(this);
    int res = MainController::getInstence()->getCamera();
    if(res != 0){
        qDebug() << "读取设备列表失败！";
        deviceListWidget->addItem("无设备");
    }else{
        QString camera_name = MainController::getInstence()->printCamera();
        deviceListWidget->addItem(camera_name);
    }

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

    connect(button1, &QPushButton::clicked, this, &MainWidget::onButton1Clicked);
    connect(button2, &QPushButton::clicked, this, &MainWidget::onButton2Clicked);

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
    monitorLayout->addLayout(deviceLayout, 1);

    this->rightLayout = new QGridLayout();
    QWidget *videoWidget1 = new QWidget(monitorWidget);  // 视频窗口1
    QWidget *videoWidget2 = new QWidget(monitorWidget);  // 视频窗口2
    QWidget *videoWidget3 = new QWidget(monitorWidget);  // 视频窗口3
    QWidget *videoWidget4 = new QWidget(monitorWidget);  // 视频窗口4

    // 设置布局来显示视频通道内容
    QVBoxLayout *videoLayout1 = new QVBoxLayout(videoWidget1);
    QVBoxLayout *videoLayout2 = new QVBoxLayout(videoWidget2);
    QVBoxLayout *videoLayout3 = new QVBoxLayout(videoWidget3);
    QVBoxLayout *videoLayout4 = new QVBoxLayout(videoWidget4);

    // 创建带边框的 QLabel 用于显示视频
    this->videoLabel1Display = new QLabel("视频通道 1", videoWidget1);
    this->videoLabel1Display->setAlignment(Qt::AlignCenter);
    this->videoLabel1Display->setStyleSheet("border: 2px solid black;");
    videoLayout1->addWidget(videoLabel1Display);

    // 获取摄像头名称
        QString camera_name = MainController::getInstence()->printCamera();

        if (camera_name == "null") {
            // 如果摄像头名称为空，则弹出提示框
            QMessageBox::warning(this, "无摄像头连接", "未检测到可用的摄像头，请更改设置后重启程序。");
        } else {
            // 如果获取到摄像头名称，启动摄像头线程
            this->camerathread = new cameraThread(camera_name);

            // 连接信号和槽
            connect(this->camerathread, SIGNAL(sendImg(QImage)), this, SLOT(reciveImg(QImage)));

            // 启动线程
            this->camerathread->start();

            //qDebug() << "打开摄像头：" << camera_name;
        }

    this->videoLabel2Display = new QLabel("视频通道 2", videoWidget2);
    this->videoLabel2Display->setAlignment(Qt::AlignCenter);
    this->videoLabel2Display->setStyleSheet("border: 2px solid black;");
    videoLayout2->addWidget(videoLabel2Display);

    this->videoLabel3Display = new QLabel("视频通道 3", videoWidget3);
    this->videoLabel3Display->setAlignment(Qt::AlignCenter);
    this->videoLabel3Display->setStyleSheet("border: 2px solid black;");
    videoLayout3->addWidget(videoLabel3Display);

    this->videoLabel4Display = new QLabel("视频通道 4", videoWidget4);
    this->videoLabel4Display->setAlignment(Qt::AlignCenter);
    this->videoLabel4Display->setStyleSheet("border: 2px solid black;");
    videoLayout4->addWidget(videoLabel4Display);

    // 在 MainWidget 中为每个视频通道创建独立的 cameraThread
    this->playthread1 = new PlayThread("../filein/2.mp4");
    this->playthread2 = new PlayThread("../filein/3.mp4");
    this->playthread3 = new PlayThread("../filein/4.mp4");

    // 将线程的信号与槽连接，更新对应的 QLabel
    connect(this->playthread1, SIGNAL(sendImg(QImage)), this, SLOT(updateVideo1(QImage)));
    connect(this->playthread2, SIGNAL(sendImg(QImage)), this, SLOT(updateVideo2(QImage)));
    connect(this->playthread3, SIGNAL(sendImg(QImage)), this, SLOT(updateVideo3(QImage)));

    // 启动线程
    playthread1->start();
    playthread2->start();
    playthread3->start();

    rightLayout->addWidget(videoWidget1, 0, 0);
    rightLayout->addWidget(videoWidget2, 0, 1);
    rightLayout->addWidget(videoWidget3, 1, 0);
    rightLayout->addWidget(videoWidget4, 1, 1);
    // 设置 QGridLayout 的间距为0
    rightLayout->setSpacing(0);

    // 设置 QGridLayout 的边距为0，避免有额外的空白区域
    rightLayout->setContentsMargins(0, 0, 0, 0);

    // 如果你还希望视频窗口之间没有额外的内边距，可以设置每个 videoLayout 的边距为0
    videoLayout1->setContentsMargins(0, 0, 0, 0);
    videoLayout2->setContentsMargins(0, 0, 0, 0);
    videoLayout3->setContentsMargins(0, 0, 0, 0);
    videoLayout4->setContentsMargins(0, 0, 0, 0);

    // 将左右布局添加到主布局中
    monitorLayout->addLayout(leftLayout, 1);
    monitorLayout->addLayout(rightLayout, 9);

    // 设置监控模式的布局
    monitorWidget->setLayout(monitorLayout);

/*--------------------------------------回放模式-------------------------------------------------------------------*/
    /*------------------------------------------ 回放模式界面----------------------------------------*/
    QWidget *playbackWidget = new QWidget(this);
    QHBoxLayout *playbackLayout = new QHBoxLayout(playbackWidget);

    // 左侧布局：包含两个按钮（视频回放和照片列表）
    QVBoxLayout *leftLayoutPlayback = new QVBoxLayout();

    // 视频回放按钮
    QPushButton *videoPlaybackBtn = new QPushButton("视频回放", this);
    videoPlaybackBtn->setFixedSize(100, 50);
    leftLayoutPlayback->addWidget(videoPlaybackBtn);

    // 照片列表按钮
    QPushButton *photoListBtn = new QPushButton("照片列表", this);
    photoListBtn->setFixedSize(100, 50);
    leftLayoutPlayback->addWidget(photoListBtn);

    leftLayoutPlayback->setStretch(0, 1);
    leftLayoutPlayback->setStretch(1, 1);

    QStackedWidget *rightStackedWidget = new QStackedWidget(this);

    // 视频回放界面
    QWidget *videoPlaybackPage = new QWidget(this);
    QHBoxLayout *videoPlaybackLayout = new QHBoxLayout(videoPlaybackPage);

    // 设置右侧区域布局
    QHBoxLayout *VideorightLayout = new QHBoxLayout();

    // 视频列表控件
    this->videoListWidget = new QListWidget(this);

    // 查询按钮
    this->queryBtn = new QPushButton("查询", this);
    queryBtn->setFixedSize(120, 40);

    this->upBtn = new QPushButton("上一页", this);
    upBtn->setFixedSize(120, 40);

    this->downBtn = new QPushButton("下一页", this);
    downBtn->setFixedSize(120, 40);

    updateVideoNameList();

    // 创建视频列表的布局
    QVBoxLayout *videoListLayout = new QVBoxLayout();
    videoListLayout->addWidget(queryBtn); // 将查询按钮放在上面
    videoListLayout->addWidget(videoListWidget);
    videoListLayout->addWidget(upBtn);
    videoListLayout->addWidget(downBtn);

    // 创建视频显示区域
    QWidget *videoBackWidget1 = new QWidget(playbackWidget);
    QHBoxLayout *videoBackLayout1 = new QHBoxLayout(videoBackWidget1);
    this->videoBackLabelDisplay = new QLabel("视频 1", videoBackWidget1);
    this->videoBackLabelDisplay->setFixedSize(420, 200);
    this->videoBackLabelDisplay->setAlignment(Qt::AlignCenter);
    this->videoBackLabelDisplay->setStyleSheet("border: 2px solid black;");
    videoBackLayout1->addWidget(videoBackLabelDisplay);

    // 创建进度条
    this->progressSlider = new QSlider(Qt::Horizontal, videoBackWidget1);
    progressSlider->setRange(0, 100);
    progressSlider->setValue(0);  // 初始化为0
    progressSlider->setStyleSheet("QSlider::groove:horizontal {background: #dcdcdc; height: 8px; border-radius: 4px;}"
                                  "QSlider::handle:horizontal {background: #4CAF50; border-radius: 4px; width: 12px;}");

    // 创建播放控制按钮
    this->startBtn = new QPushButton("播放", this);
    startBtn->setFixedSize(120, 40);
    QPushButton *takeBtn = new QPushButton("截屏", this);
    takeBtn->setFixedSize(120, 40);
    this->speedBox = new QComboBox(this);
    speedBox->setFixedSize(120, 40);
    speedBox->addItem("倍速");
    speedBox->addItem("1.0x");
    speedBox->addItem("2.0x");
    speedBox->addItem("0.5x");

    this->downBox = new QComboBox(this);
    downBox->setFixedSize(120, 40);
    downBox->addItem("导出");
    downBox->addItem("MP4");
    downBox->addItem("FLV");
    downBox->addItem("WMV");

    // 将播放控制按钮和倍速框横向排列
    QHBoxLayout *controlLayout = new QHBoxLayout();
    controlLayout->addWidget(startBtn);
    controlLayout->addWidget(takeBtn);
    controlLayout->addWidget(speedBox);
    controlLayout->addWidget(downBox);

    // 创建一个新的QWidget来容纳按钮的水平布局
    QWidget *controlWidget = new QWidget(videoBackWidget1);
    controlWidget->setLayout(controlLayout);

    // 设置右侧显示区域的布局
    QGridLayout *videorightLayout = new QGridLayout();
    videorightLayout->addWidget(videoBackWidget1);
    videorightLayout->addWidget(progressSlider);
    videorightLayout->addWidget(controlWidget);

    // 添加到主布局
    videoPlaybackLayout->addLayout(videorightLayout, 8);
    videoPlaybackLayout->addLayout(videoListLayout, 2);

    // 设置整个界面的布局
    playbackWidget->setLayout(videoPlaybackLayout);

    connect(startBtn, SIGNAL(clicked()), this, SLOT(playSlot()));
    connect(this->speedBox, SIGNAL(currentIndexChanged(int)), this, SLOT(changeSpeed(int)));
    connect(this->downBox, SIGNAL(currentIndexChanged(int)), this, SLOT(downLoad(int)));
    connect(takeBtn, &QPushButton::clicked, this, &MainWidget::takeVideoScreen);

    /*----------------------------------------- 照片列表界面----------------------------------*/
    this->photoListPage = new QWidget(this);
    QVBoxLayout *photoListLayout = new QVBoxLayout(photoListPage);

    photoListPage->installEventFilter(this);  // 安装事件过滤器
    // 创建一个水平布局来放置九宫格和列表
    QHBoxLayout *mainPhotoLayout = new QHBoxLayout();

    // 设置九宫格布局来显示照片
    this->photoGridLayout = new QGridLayout();
    photoGridLayout->setSpacing(0);  // 设置网格单元之间的间隙为 0
    photoGridLayout->setContentsMargins(0, 0, 0, 0);  // 设置布局的外边距为 0

    QString data = MainModel::getInstance()->getSavePhotoData();
//    qDebug() << "照片列表：" << data;

    // 将路径字符串按逗号分割成一个 QStringList
    QStringList photoList = data.split(",", QString::SkipEmptyParts);

    int photoCount = photoList.size();
    int rows = (photoCount + 2) / 3;  // 根据照片数量计算行数
    for (int row = 0; row < rows; ++row) {
            for (int col = 0; col < 3; ++col) {
                // 创建QLabel并设置为显示图片
                this->photoLabel = new QLabel(photoListPage);
                photoLabel->setAlignment(Qt::AlignCenter);
//                photoLabel->setStyleSheet("border: 1px solid black;");
                photoLabel->resize(200, 200);

                // 确保图片路径有效并加载图片
                if (row * 3 + col < photoCount) {
                    QString photoPath = photoList[row * 3 + col];
                    QPixmap pixmap(photoPath);

                    // 检查图片是否加载成功
                    if (!pixmap.isNull()) {
                        // 缩放图片使其适应QLabel的大小
                         photoLabel->setPixmap(pixmap.scaled(photoLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
                    } else {
                        photoLabel->setText("图片无法加载");
                    }
                    // 给每个 QLabel 添加点击事件
                    photoLabel->setCursor(Qt::PointingHandCursor);  // 设置鼠标样式为手指
                    photoLabel->installEventFilter(this);  // 安装事件过滤器来捕捉鼠标点击
                    photoLabel->setProperty("photoPath", photoPath);  // 保存图片路径到自定义属性
                } else {
                    photoLabel->setText("无图片");
                }

                // 将QLabel加入到九宫格中
                photoGridLayout->addWidget(photoLabel, row, col);
            }
        }

    // 创建 QScrollArea 并将其设置为九宫格内容
    this->photoScrollArea = new QScrollArea(photoListPage);
    photoScrollArea->setWidgetResizable(true);

    // 创建一个容器来存放九宫格布局
    this->photoWidgetContainer = new QWidget(photoListPage);
    photoWidgetContainer->setLayout(photoGridLayout);

    // 设置 QScrollArea 的内容
    photoScrollArea->setWidget(photoWidgetContainer);
    int gridHeight = rows * 130;  // 每行高度（假设每个图片大小为 160px）
    int gridWidget = 3 * 120;
    photoWidgetContainer->setMinimumHeight(gridHeight);
    photoWidgetContainer->setMinimumWidth(gridWidget);

    // 创建 QListWidget 来显示照片的属性
    this->photoWidget = new QListWidget(this);

    // 查询按钮
    QPushButton *queryPhotoBtn = new QPushButton("查询", this);
    queryPhotoBtn->setFixedSize(130, 40);

    // 取消查询按钮
    QPushButton *noQueryPhotoBtn = new QPushButton("取消查询", this);
    noQueryPhotoBtn->setFixedSize(130, 40);

    // 创建一个 QDialog 来显示日历
    QDialog *calendarDialog = new QDialog(this);
    calendarDialog->setWindowTitle("选择日期");
    calendarDialog->setModal(true);  // 设置为模态窗口，弹出时无法操作其他窗口

    // 创建一个垂直布局并将 QCalendarWidget 放入其中
    this->calendarWidget = new QCalendarWidget(calendarDialog);
    QVBoxLayout *calendarDialogLayout = new QVBoxLayout(calendarDialog);
    calendarDialogLayout->addWidget(calendarWidget);  // 将日历添加到对话框中

    // 添加一个按钮来关闭弹窗
    QPushButton *closeBtn = new QPushButton("确定", calendarDialog);
    calendarDialogLayout->addWidget(closeBtn);

    // 连接按钮点击事件，关闭对话框
    connect(closeBtn, &QPushButton::clicked, calendarDialog, &QDialog::accept);


    // 创建一个布局来放置 QListWidget
    QVBoxLayout *photoLayout = new QVBoxLayout();
    photoLayout->addWidget(queryPhotoBtn);
    photoLayout->addWidget(noQueryPhotoBtn);
    photoLayout->addWidget(photoWidget);

    // 将 QScrollArea 和 photoLayout 布局加入到水平布局中
    mainPhotoLayout->addWidget(photoScrollArea);
    mainPhotoLayout->addLayout(photoLayout);

    // 将水平布局加入到主页面的垂直布局中
    photoListLayout->addLayout(mainPhotoLayout);

    // 设置主页面的布局
    photoListPage->setLayout(photoListLayout);

    // 将页面添加到堆栈布局中
    rightStackedWidget->addWidget(videoPlaybackPage);
    rightStackedWidget->addWidget(photoListPage);

    // 设置堆栈布局的初始页面为视频回放界面
    rightStackedWidget->setCurrentIndex(0);

    // 将左侧布局和右侧堆栈布局添加到主布局
    playbackLayout->addLayout(leftLayoutPlayback, 1);
    playbackLayout->addWidget(rightStackedWidget, 9);

    mainPhotoLayout->setStretch(0, 8);  // 九宫格占比 8
    mainPhotoLayout->setStretch(1, 2);  // 列表占比 2

    // 设置回放模式的布局
    playbackWidget->setLayout(playbackLayout);

    // 将回放模式界面添加到堆栈布局中
    stackedWidget->addWidget(playbackWidget);

    // 连接信号槽：按钮点击时切换右侧堆栈布局的页面
    connect(videoPlaybackBtn, &QPushButton::clicked, [this, rightStackedWidget]() {
        rightStackedWidget->setCurrentIndex(0);  // 显示视频回放界面
    });

    connect(photoListBtn, &QPushButton::clicked, [this, rightStackedWidget]() {
        rightStackedWidget->setCurrentIndex(1);  // 显示照片列表界面
    });

    // 查询按钮点击时的操作
    connect(queryPhotoBtn, &QPushButton::clicked, this, [this, calendarDialog]() {
        // 弹出日历对话框
        calendarDialog->exec();

        // 获取选中的日期
        QDate selectedDate = this->calendarWidget->selectedDate();

        // 格式化日期为 "yyyy-MM-dd"
        QString formattedDate = selectedDate.toString("yyyy-MM-dd");

        qDebug() << "查询的日期：" << formattedDate;

        // 根据日期查询照片数据
        QString queryData = MainModel::getInstance()->getSavePhotoDataByDate(formattedDate);

        //qDebug() << "查询照片结果：" << queryData;

        // 将查询结果按逗号分割成一个 QStringList
        QStringList photoList = queryData.split(",", QString::SkipEmptyParts);

        // 获取照片数量
        int photoCount = photoList.size();
        int rows = (photoCount + 2) / 3;  // 根据照片数量计算行数

        // 清空当前的九宫格内容
        QLayoutItem* item;
        while ((item = photoGridLayout->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }

        // 根据新的查询结果重新填充九宫格
        for (int row = 0; row < rows; ++row) {
            for (int col = 0; col < 3; ++col) {
                // 创建QLabel并设置为显示图片
                QLabel *photoLabel = new QLabel(photoListPage);
                photoLabel->setAlignment(Qt::AlignCenter);
                photoLabel->resize(200, 200);

                // 确保图片路径有效并加载图片
                if (row * 3 + col < photoCount) {
                    QString photoPath = photoList[row * 3 + col];
                    QPixmap pixmap(photoPath);

                    // 检查图片是否加载成功
                    if (!pixmap.isNull()) {
                        // 缩放图片使其适应QLabel的大小
                        photoLabel->setPixmap(pixmap.scaled(photoLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
                    } else {
                        photoLabel->setText("图片无法加载");
                    }
                    // 给每个 QLabel 添加点击事件
                    photoLabel->setCursor(Qt::PointingHandCursor);  // 设置鼠标样式为手指
                    photoLabel->installEventFilter(this);  // 安装事件过滤器来捕捉鼠标点击
                    photoLabel->setProperty("photoPath", photoPath);  // 保存图片路径到自定义属性
                } else {
                    photoLabel->setText("无图片");
                }

                // 将QLabel加入到九宫格中
                photoGridLayout->addWidget(photoLabel, row, col);
            }
        }

        // 更新九宫格容器的大小，确保它适应新的内容
        int gridHeight = rows * 130;  // 每行高度（假设每个图片大小为 160px）
        int gridWidget = 3 * 120;
        photoWidgetContainer->setMinimumHeight(gridHeight);
        photoWidgetContainer->setMinimumWidth(gridWidget);
    });

    // 连接取消查询按钮点击事件
    connect(noQueryPhotoBtn, &QPushButton::clicked, this, [this]() {
        // 获取原始的照片数据
        QString data = MainModel::getInstance()->getSavePhotoData();
        //qDebug() << data;

        // 将路径字符串按逗号分割成一个 QStringList
        QStringList photoList = data.split(",", QString::SkipEmptyParts);
        int photoCount = photoList.size();
        int rows = (photoCount + 2) / 3;  // 根据照片数量计算行数

        // 清空当前的九宫格内容
        QLayoutItem* item;
        while ((item = photoGridLayout->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }

        // 根据原始照片列表重新填充九宫格
        for (int row = 0; row < rows; ++row) {
            for (int col = 0; col < 3; ++col) {
                // 创建QLabel并设置为显示图片
                this->photoLabel = new QLabel(photoListPage);
                photoLabel->setAlignment(Qt::AlignCenter);
                photoLabel->resize(200, 200);

                // 确保图片路径有效并加载图片
                if (row * 3 + col < photoCount) {
                    QString photoPath = photoList[row * 3 + col];
                    QPixmap pixmap(photoPath);

                    // 检查图片是否加载成功
                    if (!pixmap.isNull()) {
                        // 缩放图片使其适应QLabel的大小
                        photoLabel->setPixmap(pixmap.scaled(photoLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
                    } else {
                        photoLabel->setText("图片无法加载");
                    }
                    // 给每个 QLabel 添加点击事件
                    photoLabel->setCursor(Qt::PointingHandCursor);  // 设置鼠标样式为手指
                    photoLabel->installEventFilter(this);  // 安装事件过滤器来捕捉鼠标点击
                    photoLabel->setProperty("photoPath", photoPath);  // 保存图片路径到自定义属性
                } else {
                    photoLabel->setText("无图片");
                }

                // 将QLabel加入到九宫格中
                photoGridLayout->addWidget(photoLabel, row, col);
            }
        }

        // 更新九宫格容器的大小，确保它适应新的内容
        int gridHeight = rows * 130;  // 每行高度（假设每个图片大小为 160px）
        int gridWidget = 3 * 120;
        photoWidgetContainer->setMinimumHeight(gridHeight);
        photoWidgetContainer->setMinimumWidth(gridWidget);
    });

/*--------------------------------------日志-------------------------------------------------------------------*/
    // 创建logWidget
    QWidget *logWidget = new QWidget(this);
    QVBoxLayout *logLayout = new QVBoxLayout(logWidget);

    QString logData = MainModel::getInstance()->getLogs();

    // 假设logData是以换行符分隔的多条日志数据
    QStringList logs = logData.split('\n');

    // 创建表格，8行2列，传入父widget
    QTableWidget *logTable = new QTableWidget(logs.size(), 2, logWidget);

    // 设置表头
    logTable->setHorizontalHeaderLabels(QStringList() << "时间" << "日志内容");

    // 设置表格内容
    for (int i = 0; i < logs.size() && i < logTable->rowCount(); ++i) {
        // 解析每一条日志，格式为 "Log Time: 2025-01-08 10:00:00, Content: Sample log content 1"
        QString log = logs.at(i);

        // 提取时间和内容部分
        QString timePart = log.section("Time:", 1, 1).section(",", 0, 0).trimmed();
        QString contentPart = log.section("Content:", 1, 1).trimmed();

        // 设置表格中的时间和内容
        logTable->setItem(i, 0, new QTableWidgetItem(timePart));  // 时间
        logTable->setItem(i, 1, new QTableWidgetItem(contentPart)); // 日志内容
    }

    // 设置表格的列宽为等宽
    logTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // 设置文字居中显示
    for (int i = 0; i < logTable->rowCount(); ++i) {
        for (int j = 0; j < logTable->columnCount(); ++j) {
            QTableWidgetItem *item = logTable->item(i, j);
            if (item) {
                item->setTextAlignment(Qt::AlignCenter);
            }
        }
    }

    // 设置表头的背景色
    logTable->horizontalHeader()->setStyleSheet("QHeaderView::section { background-color: #D3D3D3; }");

    // 添加表格到布局
    logLayout->addWidget(logTable);

    // 将界面添加到堆栈布局中
    stackedWidget->addWidget(monitorWidget);
    stackedWidget->addWidget(playbackWidget);
    stackedWidget->addWidget(logWidget);

    // 将堆栈布局添加到主布局
    mainLayout->addWidget(stackedWidget);

    // 设置主布局
    this->setLayout(mainLayout);

    // 设置拉伸因子，顶部布局为2，堆栈布局为8
    mainLayout->setStretch(0, 1);  // 顶部布局的比例为2
    mainLayout->setStretch(1, 8);  // 堆栈布局的比例为8


    // 连接按钮，切换页面，并进行登录检查
    connect(monitorBtn, &QPushButton::clicked, [this]() {
        checkLoginAndNavigate("monitor");  // 调用登录检查函数
    });

    connect(playbackBtn, &QPushButton::clicked, [this]() {
        checkLoginAndNavigate("playback");  // 调用登录检查函数
    });

    connect(logBtn, &QPushButton::clicked, [this]() {
        checkLoginAndNavigate("log");  // 调用登录检查函数
    });

    connect(queryPhotoBtn, &QPushButton::clicked, [this]() {
        if (calendarWidget->isVisible()) {
            calendarWidget->setVisible(false);  // 如果日历已经显示，则隐藏
        } else {
            calendarWidget->setVisible(true);   // 如果日历没有显示，则显示
        }
    });

    this->init_connect();
}

// 登录检查函数
void MainWidget::checkLoginAndNavigate(const QString &action)
{
    if (isLoggedIn) {
        // 如果已登录，根据不同的按钮跳转到不同的界面
        if (action == "monitor") {
            MainModel::getInstance()->insertLog("查看监控模式");
            stackedWidget->setCurrentIndex(0);
        } else if (action == "playback") {
            MainModel::getInstance()->insertLog("查看回放模式");
            stackedWidget->setCurrentIndex(1);
        } else if (action == "log") {
            MainModel::getInstance()->insertLog("查看日志");
            stackedWidget->setCurrentIndex(2);
        } else if (action == "photo") {
            MainModel::getInstance()->insertLog("拍照");
            this->takePhoto();
        }
    } else {
        QMessageBox::warning(this, "未登录", "您尚未登录，请先登录!");
    }
}

MainWidget::~MainWidget() {

}

void MainWidget::init_connect()
{
    connect(this->profileBtn, SIGNAL(clicked()), this, SLOT(doLogin()));

    connect(this->l, SIGNAL(backMain()), this, SLOT(showMain()));
    connect(this->l, SIGNAL(backMain(QString)), this, SLOT(showMain(QString)));

    connect(this->settingsBtn, SIGNAL(clicked()), this, SIGNAL(showSet()));

    connect(takePhotoBtn, &QPushButton::clicked, this, &MainWidget::onPhotoBtnClicked);

    connect(this->l, SIGNAL(loginSuccess()), this, SLOT(onLoginSuccess()));
    connect(upBtn, &QPushButton::clicked, this, &MainWidget::showPreviousPage);
    connect(downBtn, &QPushButton::clicked, this, &MainWidget::showNextPage);
}

void MainWidget::updateTime(QLabel *label)
{
    QString currentTime = QDateTime::currentDateTime().toString("yyyy-MM-dd") + "\n" +
                              QDateTime::currentDateTime().toString(" HH:mm:ss");
    label->setText(currentTime);
}

QString MainWidget::getName()
{
    QString name = this->nameLabel->text();
    return name;
}

void MainWidget::doLogin()
{
    qDebug() << "show l";
    this->hide();
    this->l->show();
}

void MainWidget::showMain(QString name)
{
    //qDebug() << name;
    this->nameLabel->setText("你好，" + name);
    nameLabel->setStyleSheet("font-size:18px;");
    this->showMain();
}

void MainWidget::showMain()
{
    this->l->close();
    this->show();
}

void MainWidget::reciveImg(QImage img)
{
    if (img.isNull()) {
        qDebug() << "接收到空图像";
    } else {
//        qDebug() << "接收到图像, 宽：" << img.width() << " 高：" << img.height();
        this->img = img;
        update();  // 更新显示

        QPixmap pixmap = QPixmap::fromImage(this->img);
        this->videoLabel1Display->setPixmap(pixmap.scaled(this->videoLabel1Display->size()));
    }
}

void MainWidget::updateVideo1(QImage img) {
    if (!img.isNull()) {
        this->videoLabel2Display->setPixmap(QPixmap::fromImage(img).scaled(videoLabel2Display->size()));
    }
}

void MainWidget::updateVideo2(QImage img) {
    if (!img.isNull()) {
        this->videoLabel3Display->setPixmap(QPixmap::fromImage(img).scaled(videoLabel3Display->size()));
    }
}

void MainWidget::updateVideo3(QImage img) {
    if (!img.isNull()) {
        this->videoLabel4Display->setPixmap(QPixmap::fromImage(img).scaled(videoLabel4Display->size()));
    }
}

void MainWidget::updateVideo4(QImage img) {
    if (!img.isNull()) {
        this->videoBackLabelDisplay->setPixmap(QPixmap::fromImage(img).scaled(videoBackLabelDisplay->size()));
    }
}

void MainWidget::takePhoto()
{
    // 获取实时视频画面
    QImage image = camerathread->getCurrentFrame();  // 获取当前帧的接口

    if (image.isNull()) {
        qDebug() << "当前没有视频画面!";
        return;
    }

    // 获取当前时间作为文件名，避免文件名冲突
    QString path = MainModel::getInstance()->getPhotoPath();
    //qDebug() << path;
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    QString fileName = QString("%1/save_%2.png").arg(path).arg(timestamp);
    QString name = QString("save_%1.png").arg(timestamp);

    int res = MainController::getInstence()->savePhoto(name, path);
    // 保存为图片
    bool success = image.save(fileName);

    if (success) {
        qDebug() << "图片保存成功:" << fileName;

        // 弹窗提示保存成功
        QMessageBox::information(this, "保存成功", "图片已成功保存!", QMessageBox::Ok);
    } else {
        qDebug() << "图片保存失败";

        // 弹窗提示保存失败
        QMessageBox::warning(this, "保存失败", "图片保存失败，请重试!", QMessageBox::Ok);
    }
}

void MainWidget::takeVideoScreen()
{
    // 获取实时视频画面
    QImage image = camerathread->getCurrentFrame();  // 获取当前帧的接口

    if (image.isNull()) {
        qDebug() << "当前没有视频画面!";
        return;
    }

    // 获取当前时间作为文件名，避免文件名冲突
    QString path = MainModel::getInstance()->getPhotoPath();
    //qDebug() << path;
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    QString fileName = QString("%1/saveVideo_%2.png").arg(path).arg(timestamp);
    QString name = QString("saveVideo_%1.png").arg(timestamp);

    int res = MainController::getInstence()->savePhoto(name, path);
    // 保存为图片
    bool success = image.save(fileName);

    if (success) {
        //qDebug() << "图片保存成功:" << fileName;
        MainModel::getInstance()->insertLog("截图");
        // 弹窗提示保存成功
        QMessageBox::information(this, "保存成功", "图片已成功保存!", QMessageBox::Ok);
    } else {
        qDebug() << "图片保存失败";

        // 弹窗提示保存失败
        QMessageBox::warning(this, "保存失败", "图片保存失败，请重试!", QMessageBox::Ok);
    }
}

void MainWidget::onButton1Clicked()
{
    // 从布局中移除控件
    rightLayout->removeWidget(this->videoLabel2Display);
    rightLayout->removeWidget(this->videoLabel3Display);
    rightLayout->removeWidget(this->videoLabel4Display);

    // 隐藏移除的控件
    this->videoLabel2Display->hide();
    this->videoLabel3Display->hide();
    this->videoLabel4Display->hide();

    // 清除原有的布局中的 stretch 值，避免其占用空间
    rightLayout->setRowStretch(0, 1);  // 使得视频通道1占据整个空间
    rightLayout->setColumnStretch(0, 1); // 视频通道1占据整个区域

    // 在布局中只添加 videoLabel1 并放大显示
    rightLayout->addWidget(this->videoLabel1Display, 0, 0, 2, 2);  // 将 videoLabel1 放到大位置
}

void MainWidget::onButton2Clicked()
{
    // 点击 button2 后恢复田字形布局
    rightLayout->removeWidget(videoLabel1Display);

    // 显示移除的控件
    this->videoLabel2Display->show();
    this->videoLabel3Display->show();
    this->videoLabel4Display->show();

    rightLayout->addWidget(videoLabel1Display, 0, 0);  // 恢复 videoLabel1 的位置
    rightLayout->addWidget(videoLabel2Display, 0, 1);  // 恢复 videoLabel2 的位置
    rightLayout->addWidget(videoLabel3Display, 1, 0);  // 恢复 videoLabel3 的位置
    rightLayout->addWidget(videoLabel4Display, 1, 1);  // 恢复 videoLabel4 的位置

    rightLayout->setRowStretch(0, 1);  // 恢复原布局
    rightLayout->setColumnStretch(0, 1);
    rightLayout->setColumnStretch(1, 1);
    rightLayout->setRowStretch(1, 1);
}

// 拍照模式按钮点击事件
void MainWidget::onPhotoBtnClicked()
{
    checkLoginAndNavigate("photo");
}

// 监控模式按钮点击事件
void MainWidget::onMonitorBtnClicked()
{
    checkLoginAndNavigate("monitor");
}

// 回放模式按钮点击事件
void MainWidget::onPlaybackBtnClicked()
{
    checkLoginAndNavigate("playback");
}

// 日志查询按钮点击事件
void MainWidget::onLogBtnClicked()
{
    checkLoginAndNavigate("log");
}

// 登录成功后，设置 isLoggedIn 为 true
void MainWidget::onLoginSuccess()
{
    isLoggedIn = true;
}

void MainWidget::showLoginWidget()
{
    if (!isLoggedIn) {
        l->show();  // 显示登录界面
    }else{
        l->hide();  // 隐藏登录界面
    }
}

// 监听按钮事件，切换右侧界面的内容
void MainWidget::onVideoPlaybackClicked() {
    // 切换到视频回放界面
    rightStackedWidget->setCurrentIndex(0);
}

void MainWidget::onPhotoListClicked() {
    // 切换到照片列表界面
    rightStackedWidget->setCurrentIndex(1);
}

// 重写 mouseDoubleClickEvent 处理双击事件
void MainWidget::mouseDoubleClickEvent(QMouseEvent *event)
{
    // 判断鼠标点击位置是否在 videoLabel1 区域内
    if (this->videoLabel1Display->geometry().contains(event->pos())) {
        // 根据当前状态交替执行方法
        if (isSingleView) {
            onButton2Clicked();  // 恢复四通道显示
        } else {
            onButton1Clicked();  // 切换到单通道显示
        }
        // 切换状态
        isSingleView = !isSingleView;
    }
}

void MainWidget::onPhotoClicked(QListWidget *photoWidget, const QString &photoPath) {
    // 获取照片文件的信息
    QFileInfo fileInfo(photoPath);

    // 获取文件的名称
    QString fileName = fileInfo.fileName();

    // 获取文件大小
    qint64 fileSize = fileInfo.size();  // 文件大小（字节）
    QString sizeText = QString("%1 KB").arg(fileSize / 1024);  // 转为 KB

    // 加载图片并获取尺寸
    QPixmap pixmap(photoPath);
    QSize imageSize = pixmap.size();
    QString dimensions = QString("%1x%2").arg(imageSize.width()).arg(imageSize.height());

    // 更新右侧列表中的信息
    photoWidget->clear();  // 清空现有项
    photoWidget->addItem("文件名: " + fileName);
    photoWidget->addItem("文件大小: " + sizeText);
    photoWidget->addItem("尺寸: " + dimensions);
    photoWidget->addItem("文件位置: " + photoPath);

    QRegExp regex(".*save_(\\d{8})_(\\d{6}).*");
    if (regex.indexIn(photoPath) != -1) {
        QString datePart = regex.cap(1);
        QString timePart = regex.cap(2);

        // 将日期和时间拼接成一个完整的字符串
        QString datetimeString = datePart + timePart;

        // 使用 QDateTime 将其转换为日期时间对象
        QDateTime dateTime = QDateTime::fromString(datetimeString, "yyyyMMddHHmmss");

        // 格式化输出为指定格式
        QString formattedDate = dateTime.toString("yyyy年MM月\ndd日HH时mm分ss秒");

        // 打印结果
        //qDebug() << "点击照片" << fileName;
        photoWidget->addItem("拍照时间: " + formattedDate);
    }
}

bool MainWidget::eventFilter(QObject *watched, QEvent *event) {
    if (event->type() == QEvent::MouseButtonPress) {
        QLabel *photoLabel = qobject_cast<QLabel *>(watched);
        if (photoLabel) {
            // 获取图片路径
            QString photoPath = photoLabel->property("photoPath").toString();
            // 调用函数显示信息
            onPhotoClicked(photoWidget, photoPath);
            return true;  // 事件已处理
        }
    }
    if (event->type() == QEvent::MouseButtonDblClick) {
        QLabel *label = qobject_cast<QLabel *>(watched);
        if (label) {
            QString photoPath = label->property("photoPath").toString();
            if (!photoPath.isEmpty()) {
                // 创建放大查看器
                showPhotoInDialog(photoPath);
                return true;
            }
        }
    }
    return QWidget::eventFilter(watched, event);
}

// 创建放大查看器，显示图片
void MainWidget::showPhotoInDialog(const QString &photoPath) {
    QDialog *photoDialog = new QDialog(this);
    photoDialog->setWindowTitle("查看图片");

    // 创建一个 QLabel 显示放大的图片
    QLabel *photoLabel = new QLabel(photoDialog);
    QPixmap pixmap(photoPath);

    // 如果图片加载成功，则显示
    if (!pixmap.isNull()) {
        photoLabel->setPixmap(pixmap.scaled(800, 600, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        photoLabel->setText("图片无法加载");
    }

    // 设置布局
    QVBoxLayout *layout = new QVBoxLayout(photoDialog);
    layout->addWidget(photoLabel);

    // 设置对话框大小
    photoDialog->resize(800, 600);
    photoDialog->exec();  // 弹出对话框
}

void MainWidget::onQueryButtonClicked() {
    calendarWidget->setVisible(false);
}

void MainWidget::playSlot()
{
    QString data = MainModel::getInstance()->getVideoData();

    // 将路径字符串按逗号分割成一个 QStringList
    QStringList videoList = data.split(",", QString::SkipEmptyParts);
    int videoCount = videoList.size();
    QString video = videoList[videoCount - 2];
    if(this->playStatus == false){
        if(this->startStatus == false){
            this->videothread1 = new VideoThread(video);
            qDebug() << "打开视频";
            connect(this->videothread1, SIGNAL(sendImg(QImage)), this, SLOT(updateVideo4(QImage)));
            this->videothread1->start();
            this->startStatus = true;
        }
        this->playStatus = true;
        this->videothread1->playStatus = true;
        this->startBtn->setText("暂停");
    }else{
        this->videothread1->playStatus = false;
        this->playStatus = false;           //控制按钮文字/图片
        this->startBtn->setText("播放");
    }
}

void MainWidget::changeSpeed(int index)
{
    if(index == 1){
        this->videothread1->speed = 40;
    }else if(index == 2){
        this->videothread1->speed = 20;
    }else if(index == 3){
        this->videothread1->speed = 80;
    }
}

void MainWidget::downLoad(int index)
{
    QString data = MainModel::getInstance()->getVideoData();

    // 将路径字符串按逗号分割成一个 QStringList
    QStringList videoList = data.split(",", QString::SkipEmptyParts);
    int videoCount = videoList.size();
    QString video = videoList[videoCount - 2];
    // 获取文件名部分
    QFileInfo fileInfo(video);

    // 提取文件名，去掉扩展名
    QString baseFileName = fileInfo.completeBaseName(); // 提取不带扩展名的文件名

    QString outputFileName;
    if(index == 1){
        // 如果是 index 1，保存为 .mp4
        outputFileName = baseFileName + ".mp4";
    }else if(index == 2){
        // 如果是 index 2，保存为 .flv
        outputFileName = baseFileName + ".flv";
    }else if(index == 3){
        // 如果是 index 3，保存为 .wmv
        outputFileName = baseFileName + ".wmv";
    }

    // 定义输出文件路径
    QString outputFilePath = "../save_video/" + outputFileName;

    // 继续处理视频转换操作
    TranceCode trance(video, outputFilePath);
    trance.initDecode();
    trance.initEncode();
    trance.trance();
    EncodeToH264 toh264;
    toh264.prepareEncoder();

    MainModel::getInstance()->insertLog("导出视频" + outputFileName);
    QMessageBox::information(this, "导出成功", "视频已成功导出至 " + outputFilePath);
}

void MainWidget::updateProgress(int progress)
{
     progressSlider->setValue(progress);  // 更新进度条的值
}

void MainWidget::updateVideoNameList() {
    videoListWidget->clear();

    QString nameData = MainModel::getInstance()->getVideoNameData();
    // 将路径字符串按逗号分割成一个 QStringList
    this->videoNameList = nameData.split(",", QString::SkipEmptyParts);

    // 计算当前页面要显示的元素
    int startIndex = currentPage * itemsPerPage;
    int endIndex = qMin(startIndex + itemsPerPage, videoNameList.size());

    // 添加当前页的视频项到列表
    for (int i = startIndex; i < endIndex; ++i) {
        videoListWidget->addItem(videoNameList[i]);
    }
}

void MainWidget::showPreviousPage() {
    if (currentPage > 0) {
        currentPage--;
        updateVideoNameList();
    }
}

void MainWidget::showNextPage() {
    int maxPage = (videoNameList.size() - 1) / itemsPerPage;
    if (currentPage < maxPage) {
        currentPage++;
        updateVideoNameList();
    }
}

void MainWidget::paintEvent(QPaintEvent *event)
{
    if(!this->img.isNull()){
        this->videoLabel1Display->setPixmap(QPixmap::fromImage(this->img).scaled(this->videoLabel1Display->size()));
    }
}
