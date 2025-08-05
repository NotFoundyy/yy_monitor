#ifndef USERMODEL_H
#define USERMODEL_H
#include <QString>
#include "singletondb.h"
//用户模型--单例：与数据库交互
class UserModel{
public:
    static UserModel * getInstance();
    int getUserByNameAndPwd(QString user_name, QString user_pwd);
    int updateUserStatus(QString user_name, int status);
    int insertUser(QString username, QString account, QString password);
private:
    static UserModel * userModel;
    UserModel();
};

#endif // USERMODEL_H
