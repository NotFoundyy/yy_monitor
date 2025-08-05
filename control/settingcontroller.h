#ifndef SETTINGCONTROLLER_H
#define SETTINGCONTROLLER_H

#include "model/settingmodel.h"

class SettingController
{
public:
    ~SettingController();
    static SettingController * getInstence();

private:
    SettingController();
    static SettingController * control;
    SettingModel * settingmodel;
};

#endif // SETTINGCONTROLLER_H
