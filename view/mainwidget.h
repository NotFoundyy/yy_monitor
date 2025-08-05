#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QTimer>
#include <QString>
#include <QPaintEvent>
#include <QList>
#include <QGridLayout>
#include <QStackedLayout>
#include <QStackedWidget>
#include <QStandardItemModel>
#include <QScrollArea>
#include <QListWidget>
#include <QCalendarWidget>
#include "loginwidget.h"
#include "thread/camerathread.h"
#include "thread/playthread.h"
#include "playbackwidget.h"
#include "model/encodetoh264.h"
#include "thread/videothread.h"
#include "model/trancecode.h"
#include <QTableWidget>

class MainWidget : public QWidget
{
    Q_OBJECT

public:
    MainWidget(QWidget *parent = nullptr);
    ~MainWidget();
    void init_connect();
private:
    QLabel *systemNameLabel, *logoLabel, *timeLabel, *nameLabel,
            *videoLabel1Display, *videoLabel2Display, *videoLabel3Display, *videoLabel4Display,
            *videoBackLabelDisplay;
    QPushButton *monitorBtn, *playbackBtn, *logBtn, *settingsBtn, *takePhotoBtn,
    *profileBtn, *startBtn;
    QComboBox *speedBox, *downBox;
    void updateTime(QLabel *label);
    LoginWidget *l;
    cameraThread *camerathread;
    PlayThread *playthread1, *playthread2, *playthread3;
    VideoThread *videothread1;
    QImage img;
    QImage video1;
    QGridLayout *rightLayout;
    bool isSingleView;  // 用来跟踪当前的显示状态（单通道或四通道）
    bool isLoggedIn = true;  // 用于标记是否已登录
    void showLoginWidget();
    QStackedWidget *stackedWidget;
    QStackedWidget *rightStackedWidget;
    QListWidget *photoWidget;
    QLabel *photoLabel;
    QWidget *photoListPage;
    QStringList allPhotosList;
    QCalendarWidget *calendarWidget;
    QGridLayout *photoGridLayout;
    QWidget *photoWidgetContainer;
    QScrollArea *photoScrollArea;
    bool playStatus;
    bool startStatus;
    QSlider *progressSlider;  // 进度条
    QListWidget *videoListWidget;
    QPushButton *queryBtn;
    QPushButton *upBtn;
    QPushButton *downBtn;
    QStringList videoNameList;
    int currentPage;
    const int itemsPerPage;
    void updateVideoNameList();
public slots:
    QString getName();
    void doLogin();
    void showMain(QString name);
    void showMain();
    void reciveImg(QImage img);
    void onButton1Clicked();  // 放大视频通道1
    void onButton2Clicked();  // 恢复田字形布局
    void updateVideo1(QImage img);
    void updateVideo2(QImage img);
    void updateVideo3(QImage img);
    void updateVideo4(QImage img);
    void takePhoto();  // 拍照按钮点击槽函数
    void takeVideoScreen();
    void checkLoginAndNavigate(const QString &action);
    void onMonitorBtnClicked();
    void onPlaybackBtnClicked();
    void onLogBtnClicked();
    void onLoginSuccess();
    void onPhotoBtnClicked();
    void onVideoPlaybackClicked();
    void onPhotoListClicked();
    void onPhotoClicked(QListWidget *photoWidget, const QString &photoPath);
    bool eventFilter(QObject *watched, QEvent *event);
    void showPhotoInDialog(const QString &photoPath);
    void onQueryButtonClicked();
    void playSlot();
    void changeSpeed(int index);
    void downLoad(int index);
    void updateProgress(int progress);  // 更新进度条的槽函数
    void showPreviousPage();
    void showNextPage();
signals:
    void showSet();
    void showSet(QString);
protected:
    void paintEvent(QPaintEvent *event);
    void mouseDoubleClickEvent(QMouseEvent *event);
};

#endif // MAINWIDGET_H
