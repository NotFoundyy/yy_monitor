#include "usermodel.h"
#include <QDebug>
#include <QTime>
UserModel * UserModel::userModel = nullptr;

UserModel::UserModel()
{

}
UserModel * UserModel::getInstance(){
    if(UserModel::userModel == nullptr){
        UserModel::userModel = new UserModel;
    }
    return UserModel::userModel;
}
int UserModel::getUserByNameAndPwd(QString user_name, QString user_pwd){
    char sql[256];
    sprintf(sql, "select * from Users where username = '%s' and password = '%s'",
            user_name.toStdString().c_str(), user_pwd.toStdString().c_str());
    qDebug() << sql << "--sql";
    char ** qres = nullptr;
    int row = 0, col = 0;
    int res = SingletonDB::getInstance()->doSelect(sql, qres, row, col);
    if(res == 0){
        if(row == 0){
            return -1;
        }else{
            return 0;
        }
    }else{
        return -2;
    }
}

int UserModel::updateUserStatus(QString user_name, int status)
{
    QString sql = QString("update Users set status = %1 where username = '%2';")
            .arg(status).arg(user_name);
    qDebug() << "UserModel::updateUserStatus - 37;" << sql;
    return SingletonDB::getInstance()->doInUpDel(sql);
}

int UserModel::insertUser(QString username, QString account, QString password)
{
    QString regi_time = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString sql = QString("insert into Users(username, account, password, regi_time)values('%1', '%2', '%3', '%4');")
            .arg(username).arg(account).arg(password).arg(regi_time);
    qDebug() << "UserModel::insertUser-47;" << sql;
    return SingletonDB::getInstance()->doInUpDel(sql);
}
