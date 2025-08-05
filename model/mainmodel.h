#ifndef MAINMODEL_H
#define MAINMODEL_H
#include <QString>
#include "singletondb.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QSqlError>

class MainModel
{
public:
    static MainModel * getInstance();
    int getCamera();
    QString printCamera();
    QString getPhotoPath();
    int insertPhoto(QString name, QString path);
    QString getSavePhotoData();
    int fieldCount;
    QString getSavePhotoDataByDate(const QString date);
    QString getVideoPath();
    QString getTime();
    int insertVideo(QString name, QString path, QString cover);
    QString getVideoData();
    QString getVideoNameData();
    int insertLog(QString content);
    QString getLogs();
private:
    static MainModel * mainModel;
    MainModel();
    sqlite3 * pdb;
};

#endif // MAINMODEL_H
