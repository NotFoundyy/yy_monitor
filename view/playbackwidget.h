#ifndef PLAYBACKWIDGET_H
#define PLAYBACKWIDGET_H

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
#include <QWidget>
#include <QStackedWidget>

class PlayBackWidget : public QWidget
{
    Q_OBJECT
public:
    PlayBackWidget(QWidget *parent = nullptr);
    ~PlayBackWidget();
    void init_connect();
private:
    QLabel *systemNameLabel, *logoLabel, *timeLabel, *nameLabel,
            *videoLabel1, *videoLabel2, *videoLabel3, *videoLabel4, *videoLabel0;
    QPushButton *monitorBtn, *playbackBtn, *logBtn, *settingsBtn, *takePhotoBtn,
    *profileBtn;
    void updateTime(QLabel *label);
    QStackedWidget *stackedWidget;  // 用于显示不同的界面
    QWidget *videoWidget;
    QGridLayout *videoLayout;
public slots:

signals:

protected:

};

#endif // PLAYBACKWIDGET_H
