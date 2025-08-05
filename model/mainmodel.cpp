#include "mainmodel.h"
#include <QTime>
#include <QTableWidget>

MainModel * MainModel::mainModel = nullptr;

MainModel * MainModel::getInstance()
{
    if(MainModel::mainModel == nullptr){
        MainModel::mainModel = new MainModel;
    }
    return MainModel::mainModel;
}

int MainModel::getCamera()
{
    char ** qres = nullptr;
    int row = 0, col = 0;
    QString sql = QString("select camera_name from Settings where setting_id = '1';");
    //qDebug() << "MainModel::getCamera - 15;" << sql;
    return SingletonDB::getInstance()->doSelect(sql, qres, row, col);
}

QString MainModel::printCamera()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("monitor.db");

    if (!db.open()) {
        qDebug() << "Error: Database not open!";
        return "";
    }

    QSqlQuery query(db);
    bool ok = query.exec("SELECT camera_name FROM Settings;");

    if (!ok) {
        qDebug() << "Error executing query:" << query.lastError().text();
        db.close();  // 关闭数据库连接
        return "";
    }

    if (!query.next()) {
        qDebug() << "No data found.";
        db.close();  // 关闭数据库连接
        return "";
    }

    int camera_name = query.record().indexOf("camera_name");
    if (camera_name == -1) {
        qDebug() << "camera_name field not found!";
        db.close();  // 关闭数据库连接
        return "";
    }

    QVariant value = query.value(camera_name);
    db.close();  // 关闭数据库连接

    return value.toString();
}


QString MainModel::getPhotoPath()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("monitor.db");

    // 尝试打开数据库
    if (!db.open()) {
        qDebug() << "Error: Database not open!";
        return "";
    } else {
//        qDebug() << "Database opened successfully!";
    }

    // 执行查询语句
    QSqlQuery query;
    bool ok = query.exec("SELECT photo_path FROM Settings WHERE setting_id = '1';");
    if (!ok) {
        qDebug() << "Error executing query:" << query.lastError().text();
        return "";
    }
    // 检查是否有数据
    if (!query.next()) {
        qDebug() << "No data found for photo_path.";
        return "";
    }
    // 获取字段的索引
    int photo_path = query.record().indexOf("photo_path");
    if (photo_path == -1) {
        qDebug() << "photo_path field not found!";
        return "";
    }
    // 获取并返回值
    QVariant value = query.value(photo_path);
    //qDebug() << "Fetched photo_path:" << value.toString();

    return value.toString();
}

int MainModel::insertPhoto(QString name, QString path)
{
    QString regi_time = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString sql = QString("insert into Screenshots(screenshot_name, screenshot_time, storage_path)values('%1', '%2', '%3');")
            .arg(name).arg(regi_time).arg(path);
    //qDebug() << "MainModel::insertPhoto-105;" << sql;
    return SingletonDB::getInstance()->doInUpDel(sql);
}

QString MainModel::getSavePhotoData()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("monitor.db");

    // 尝试打开数据库
    if (!db.open()) {
        qDebug() << "Error: Database not open!";
        return "";
    }

    // 执行查询语句
    QSqlQuery query;
    bool ok = query.exec("SELECT screenshot_name, storage_path FROM Screenshots;");
    if (!ok) {
        qDebug() << "Error executing query:" << query.lastError().text();
        return "";
    }

    // 获取字段数据
    QString result;
    while (query.next()) {
        QVariant screenshotName = query.value("screenshot_name");
        QVariant storagePath = query.value("storage_path");

        // 将数据转为字符串并添加到结果中
        result += QString("%1/%2,")
                .arg(storagePath.toString())
                .arg(screenshotName.toString());
    }
//    qDebug() << result;
    return result;
}

QString MainModel::getSavePhotoDataByDate(const QString date)
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("monitor.db");

    // 尝试打开数据库
    if (!db.open()) {
        qDebug() << "Error: Database not open!";
        return "";
    }

    // 创建查询语句，过滤条件是日期
    QSqlQuery query;
    QString queryString = QString("SELECT screenshot_name, storage_path FROM Screenshots WHERE screenshot_time LIKE '%1%%';").arg(date);

    bool ok = query.exec(queryString);
    if (!ok) {
        qDebug() << "Error executing query:" << query.lastError().text();
        return "";
    }

    // 获取字段数据
    QString result;
    while (query.next()) {
        QVariant screenshotName = query.value("screenshot_name");
        QVariant storagePath = query.value("storage_path");

        // 将数据转为字符串并添加到结果中
        result += QString("%1/%2,")
                .arg(storagePath.toString())
                .arg(screenshotName.toString());
    }

    return result;
}

QString MainModel::getVideoPath()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "getVideoPath");
    db.setDatabaseName("monitor.db");
    // 尝试打开数据库
    if (!db.open()) {
        qDebug() << "Error: Database not open!";
        return "";
    } else {
        //qDebug() << "Database opened successfully!";
    }

    // 执行查询语句
    QSqlQuery query;
    bool ok = query.exec("SELECT video_path FROM Settings WHERE setting_id = '1';");
    if (!ok) {
        qDebug() << "Error executing query:" << query.lastError().text();
        return "";
    }
    // 检查是否有数据
    if (!query.next()) {
        qDebug() << "No data found for photo_path.";
        return "";
    }
    // 获取字段的索引
    int video_path = query.record().indexOf("video_path");
    if (video_path == -1) {
        qDebug() << "video_path field not found!";
        return "";
    }
    // 获取并返回值
    QVariant value = query.value(video_path);
    //qDebug() << "Fetched video_path:" << value.toString();

    return value.toString();
}

QString MainModel::getTime()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("monitor.db");

    // 尝试打开数据库
    if (!db.open()) {
        qDebug() << "Error: Database not open!";
        return "";
    } else {
        //qDebug() << "Database opened successfully!";
    }

    // 执行查询语句
    QSqlQuery query;
    bool ok = query.exec("SELECT capture_time FROM Settings WHERE setting_id = '1';");
    if (!ok) {
        qDebug() << "Error executing query:" << query.lastError().text();
        return "";
    }
    // 检查是否有数据
    if (!query.next()) {
        qDebug() << "No data found for capture_time.";
        return "";
    }
    // 获取字段的索引
    int capture_time = query.record().indexOf("capture_time");
    if (capture_time == -1) {
        qDebug() << "capture_time field not found!";
        return "";
    }
    // 获取并返回值
    QVariant value = query.value(capture_time);
    //qDebug() << "Fetched capture_time:" << value.toString();

    return value.toString();
}

int MainModel::insertVideo(QString name, QString path, QString cover)
{
    QString regi_time = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString sql = QString("insert into Videos(video_name, storage_path, cover_image, video_time)values('%1', '%2', '%3', '%4');")
            .arg(name).arg(path).arg(cover).arg(regi_time);
    //qDebug() << "MainModel::insertVideo-258;" << sql;
    return SingletonDB::getInstance()->doInUpDel(sql);
}

QString MainModel::getVideoData()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("monitor.db");
    QSqlDatabase::removeDatabase("getSavePhotoDataByDate");
    // 尝试打开数据库
    if (!db.open()) {
        qDebug() << "Error: Database not open!";
        return "";
    }

    // 执行查询语句
    QSqlQuery query;
    bool ok = query.exec("SELECT video_name, storage_path FROM Videos;");
    if (!ok) {
        qDebug() << "Error executing query:" << query.lastError().text();
        return "";
    }

    // 获取字段数据
    QString result;
    while (query.next()) {
        QVariant screenshotName = query.value("video_name");
        QVariant storagePath = query.value("storage_path");

        // 将数据转为字符串并添加到结果中
        result += QString("%1/%2,")
                .arg(storagePath.toString())
                .arg(screenshotName.toString());
    }
    //qDebug() << result;
    return result;
}

QString MainModel::getVideoNameData()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "getVideoNameData");
    db.setDatabaseName("monitor.db");
    // 尝试打开数据库
    if (!db.open()) {
        qDebug() << "Error: Database not open!";
        return "";
    }

    // 执行查询语句
    QSqlQuery query;
    bool ok = query.exec("SELECT video_name FROM Videos;");
    if (!ok) {
        qDebug() << "Error executing query:" << query.lastError().text();
        return "";
    }

    // 获取字段数据
    QString result;
    while (query.next()) {
        QVariant videoName = query.value("video_name");

        // 将数据转为字符串并添加到结果中
        result += videoName.toString() + ",";
    }

    // 去掉最后一个多余的逗号
    if (!result.isEmpty()) {
        result.chop(1);
    }
    return result;
}

int MainModel::insertLog(QString content)
{
    QString logs = content;
    QString regi_time = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString sql = QString("insert into Logs(log_time, content)values('%1', '%2');")
            .arg(regi_time).arg(logs);

    return SingletonDB::getInstance()->doInUpDel(sql);
}

QString MainModel::getLogs()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "getLogs");
    db.setDatabaseName("monitor.db");

    // 尝试打开数据库
    if (!db.open()) {
        qDebug() << "Error: Database not open!";
        return "";
    }

    // 执行查询语句，获取 `log_time` 和 `content` 字段
    QSqlQuery query;
    bool ok = query.exec("SELECT log_time, content FROM Logs;");
    if (!ok) {
        qDebug() << "Error executing query:" << query.lastError().text();
        return "";
    }

    // 获取字段数据
    QString result;
    while (query.next()) {
        QString logTime = query.value("log_time").toString();
        QString content = query.value("content").toString();

        // 将数据格式化为字符串并添加到结果中
        result += "Log Time: " + logTime + ", Content: " + content + "\n";
    }

    return result;
}

MainModel::MainModel()
{

}
