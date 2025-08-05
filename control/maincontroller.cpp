#include "maincontroller.h"
#include <QDebug>
MainController * MainController::control = nullptr;
MainController::~MainController()
{

}

MainController *MainController::getInstence()
{
    if(MainController::control == nullptr){
        MainController::control = new MainController;
    }
    return MainController::control;
}

int MainController::getCamera()
{
    //qDebug() << "getCamera -control-";
    int res = mainmodel->getCamera();
    if(res == 0){
        //qDebug() << "获取设备列表成功！";
        return res;
    }else {
        qDebug() << "获取设备列表失败！";
    }
}

QString MainController::printCamera()
{
    QString name = mainmodel->printCamera();
    //qDebug() << "获取设备名称成功！";
    return name;
}

int MainController::savePhoto(QString name, QString path)
{
    qDebug() << name << "-control-" << time << path;
    int res = mainmodel->insertPhoto(name, path);
    return res;
}

MainController::MainController()
{
    mainmodel = MainModel::getInstance();
}
