#include "singletondb.h"

SingletonDB::GC SingletonDB::GC::gc;
SingletonDB * SingletonDB::singleton = nullptr;

SingletonDB::SingletonDB()
{
    this->openDB();
}

void SingletonDB::openDB()
{
    int res = sqlite3_open("monitor.db", &this->pdb);
    if(res != SQLITE_OK){
        qDebug() << "open db error";
    }
}

void SingletonDB::closeDB()
{
    sqlite3_close(this->pdb);
    this->pdb = nullptr;
}

SingletonDB *SingletonDB::getInstance()
{
    if(SingletonDB::singleton == nullptr){
        //qDebug() << "first time create";
        SingletonDB::singleton = new SingletonDB();
    }else{
        //qDebug() << "already created";
    }
    return SingletonDB::singleton;
}

int SingletonDB::doInUpDel(QString sql)
{
    int res = sqlite3_exec(this->pdb, sql.toUtf8(), nullptr, nullptr, &this->errmsg);
    if(res != SQLITE_OK){
        qDebug() << "do doInUpDel error" << this->errmsg;
        return -1;
    }
    return 0;
}

int SingletonDB::doSelect(QString sql, char **&qres, int &row, int &col)
{
    int res = sqlite3_get_table(this->pdb, sql.toUtf8(), &qres, &row, &col, &this->errmsg);
    if(res != SQLITE_OK){
        qDebug() << "do doSelect error" << this->errmsg;
        return -1;
    }
    return 0;
}
