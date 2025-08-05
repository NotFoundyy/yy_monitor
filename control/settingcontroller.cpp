#include "settingcontroller.h"
#include <QDebug>

SettingController * SettingController::control = nullptr;
SettingController *SettingController::getInstence()
{
    if(SettingController::control == nullptr){
        SettingController::control = new SettingController;
    }
    return SettingController::control;
}

SettingController::SettingController()
{
    settingmodel = SettingModel::getInstance();
}
