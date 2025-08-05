#ifndef MYCONTROLLER_H
#define MYCONTROLLER_H

#include "model/usermodel.h"

class MyController{
public:
    ~MyController();
    static MyController * getInstence();
    int doLogin(QString user_name, QString user_pwd);
    int doReg(QString username, QString account, QString password);
private:
    MyController();
    static MyController * control;
    UserModel * usermodel;
};

#endif // MYCONTROLLER_H
