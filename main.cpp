#include "view/mainwidget.h"
#include <QApplication>
#include "sqlite3.h"
#include <QDebug>
#include "model/singletondb.h"
#include "model/usermodel.h"
#include "view/startview.h"
#include "view/settingview.h"
#include "view/loginwidget.h"
#include "view/registerwidget.h"
#include "view/mainwidget.h"
#include "view/playwidget.h"
#include "view/camerawidget.h"
#include "view/playbackwidget.h"
extern "C"{
    #include "libavcodec/avcodec.h"
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
//开机动画
    StartView view;
    view.show();

//设置界面
//    SettingView s;
//    s.show();

//登录界面
//    LoginWidget l;
//    l.show();

//主界面
//    MainWidget m;
//    m.show();

    return a.exec();
}
