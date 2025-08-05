#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QTimer>
#include <QString>
#include <QPaintEvent>
#include <QList>
#include "registerwidget.h"
#include "model/mainmodel.h"

class LoginWidget : public QWidget
{
    Q_OBJECT
public:
    explicit LoginWidget(QWidget *parent = nullptr);
    ~LoginWidget();
    void init_control();
    void load_data();
    void init_connect();
    void doClear();
    void initQss();

private:
    QLabel *userLabel, *pwdLabel, *regLabel, *codeImageLabel;
    QLineEdit *userEdit, *pwdEdit, *regEdit;
    QPushButton *loginBtn, *regBtn, *codeBtn, *quitBtn, *eyeBtn;
    QString codeNum;
    RegisterWidget *r;
signals:
    void backMain();
    void backMain(QString);
    void loginSuccess();
public slots:
    void doLogin();
    void doRegister();
    void showSelf();
    void showSelf(QString name);
    void hidePwd();
    void onLoginSuccess();
    QString generateCaptchaImage();
protected:
    void paintEvent(QPaintEvent *event);
};

#endif // LOGINWIDGET_H
