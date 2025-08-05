#include "mycontroller.h"
#include <QDebug>
MyController * MyController::control = nullptr;
MyController * MyController::getInstence(){
    if(MyController::control == nullptr){
        MyController::control = new MyController;
    }
    return MyController::control;
}

int MyController::doLogin(QString user_name, QString user_pwd){
    qDebug() << user_name << "-control-" << user_pwd;
    int res = usermodel->getUserByNameAndPwd(user_name, user_pwd);
    if(res == 0){
        res = UserModel::getInstance()->updateUserStatus(user_name, 1);
    }
    return res;
}

int MyController::doReg(QString username, QString account, QString password)
{
    qDebug() << username << "-control-" << account << password;
    int res = usermodel->insertUser(username, account, password);
    if(res == 0){
        res = UserModel::getInstance()->updateUserStatus(username, 1);
    }
    return res;
}

MyController::MyController(){
    usermodel = UserModel::getInstance();
}
