#ifndef SETTINGMODEL_H
#define SETTINGMODEL_H
#include <QString>
#include "singletondb.h"

class SettingModel
{
public:
    static SettingModel * getInstance();
    int insertSet(QString video_path, QString photo_path, QString capture_time, QString camera_name);

private:
    static SettingModel * settingModel;
    SettingModel();
};

#endif // SETTINGMODEL_H
