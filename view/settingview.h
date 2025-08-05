#ifndef SETTINGVIEW_H
#define SETTINGVIEW_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QTimer>
#include <QString>
#include <QPaintEvent>
#include <QList>
#include <QComboBox>
#include "mainwidget.h"

class SettingView : public QWidget
{
    Q_OBJECT
public:
    explicit SettingView(QWidget *parent = nullptr);
    ~SettingView();
    void init_control();
    void load_data();
    void init_connect();
    void doClear();
    void initQss();

private:
    QLabel *titleLabel, *videoLabel, *photoLabel, *timeLabel, *cameraLabel;
    QLineEdit *videoEdit, *photoEdit;
    QComboBox *timeBox, *cameraBox;
    QPushButton *videoBtn, *photoBtn, *okBtn, *escBtn;
    MainWidget *m;

public slots:
    void doYes();
    void doEsc();
    void showSelf();
    void showSelf(QString);
    void doMain();
protected:
    //重写重绘事件
    void paintEvent(QPaintEvent *event);
};

#endif // SETTINGVIEW_H
