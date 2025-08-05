#ifndef MAINCONTROLLER_H
#define MAINCONTROLLER_H

#include "model/mainmodel.h"

class MainController
{
public:
    ~MainController();
    static MainController *getInstence();
    int getCamera();
    QString printCamera();
    int savePhoto(QString name, QString path);
private:
    MainController();
    static MainController * control;
    MainModel *mainmodel;
};

#endif // MAINCONTROLLER_H
