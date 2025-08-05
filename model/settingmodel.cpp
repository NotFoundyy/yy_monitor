#include "settingmodel.h"
#include <QDebug>
#include <QTime>
SettingModel * SettingModel::settingModel = nullptr;

SettingModel *SettingModel::getInstance()
{
    if(SettingModel::settingModel == nullptr){
        SettingModel::settingModel = new SettingModel;
    }
    return SettingModel::settingModel;
}

int SettingModel::insertSet(QString video_path, QString photo_path, QString capture_time, QString camera_name)
{
    SingletonDB * instance = SingletonDB::getInstance();
    qDebug() << instance;

    char ** qres = nullptr;
    int row = 0, col = 0;
    QString sql = "select * from Settings where setting_id = '1';";
    int res = instance->doSelect(sql, qres, row, col);
    if(res == 0){
        sql = QString("update Settings set video_path = '%1', photo_path = '%2', capture_time = '%3', camera_name = '%4' WHERE setting_id = %5;")
                 .arg(video_path).arg(photo_path).arg(capture_time).arg(camera_name).arg("1");
         qDebug() << "UserModel::insertSet-25;" << sql;
         qDebug() << "更新设置成功！";
         return SingletonDB::getInstance()->doInUpDel(sql);
    }else{
        sql = QString("insert into Settings(video_path, photo_path, capture_time, camera_name)values('%1', '%2', '%3', '%4');")
                 .arg(video_path).arg(photo_path).arg(capture_time).arg(camera_name);
         qDebug() << "UserModel::insertSet-31;" << sql;
         qDebug() << "新增设置成功！";
         return SingletonDB::getInstance()->doInUpDel(sql);
    }
}

SettingModel::SettingModel()
{

}
