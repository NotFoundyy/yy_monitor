#ifndef SINGLETONDB_H
#define SINGLETONDB_H
#include "sqlite3.h"
#include <QString>
#include <QDebug>
class SingletonDB
{
private:
    SingletonDB();
    static SingletonDB * singleton;
    void openDB();

    sqlite3 * pdb;
    char * errmsg;
    class GC{
    public:~GC(){
            if(singleton != nullptr){
                qDebug() << "Here destory the m_pSingleton..." << endl;
                delete singleton;
                singleton = nullptr;
            }
        }
        static GC gc;
    };

public:
    static SingletonDB * getInstance();
    int doInUpDel(QString sql);
    int doSelect(QString sql, char ** &qres, int &row, int &col);
    void closeDB();
};

#endif // SINGLETONDB_H
