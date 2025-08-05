#include "registerwidget.h"
#include <QIcon>
#include <QPalette>
#include <QBrush>
#include <QMessageBox>
#include <QComboBox>
#include <QRegExp>
#include <QValidator>
#include <QList>
#include "control/mycontroller.h"
#include <QCryptographicHash>
#include <QCoreApplication>

RegisterWidget::RegisterWidget(QWidget *parent) : QWidget(parent)
{
    //窗口设置
    this->setWindowIcon(QIcon("../img/icon.png"));
    this->setWindowTitle("注册界面");
    this->resize(780,450);
    //背景图
    QPalette palet(palette());
    QPixmap pixmap("../img/back.png");
    palet.setBrush(QPalette::Background,QBrush(pixmap));
    this->setPalette(palet);
    //静态控件加载
    this->init_control();
    this->init_connect();
}

RegisterWidget::~RegisterWidget()
{

}

void RegisterWidget::init_control()
{
    this->userLabel = new QLabel("用户名",this);
    this->userLabel->setStyleSheet("font-size:18px;color:black;");
    this->userLabel->setGeometry(230, 60, 100, 50);

    this->nameLabel = new QLabel("昵称",this);
    this->nameLabel->setStyleSheet("font-size:18px;color:black;");
    this->nameLabel->setGeometry(230, 100, 100, 50);

    this->pwdLabel = new QLabel("密  码",this);
    this->pwdLabel->setStyleSheet("font-size:18px;color:black;");
    this->pwdLabel->setGeometry(230, 140, 100, 50);

    this->repwdLabel = new QLabel("确认密码",this);
    this->repwdLabel->setStyleSheet("font-size:18px;color:black;");
    this->repwdLabel->setGeometry(230, 180, 100, 50);

    //用户名Edit
    QRegExp rx("[A-Za-z0-9_]+");
    QRegExpValidator *validator = new QRegExpValidator(rx, this);

    this->userEdit = new QLineEdit("", this);
    this->userEdit->setPlaceholderText("用户名");
    this->userEdit->setMaxLength(10);
    this->userEdit->setStyleSheet("width:200px;height:30px;border:none;border-radius:10px;");
    this->userEdit->move(330, 70);
    userEdit->setValidator(validator);

    this->nameEdit = new QLineEdit("", this);
    this->nameEdit->setPlaceholderText("昵称");
    this->nameEdit->setMaxLength(10);
    this->nameEdit->setStyleSheet("width:200px;height:30px;border:none;border-radius:10px;");
    this->nameEdit->move(330, 110);
    userEdit->setValidator(validator);

    //密码Edit
    this->pwdEdit = new QLineEdit("", this);
    this->pwdEdit->setPlaceholderText("密  码");
    this->pwdEdit->setEchoMode(QLineEdit::Normal);
    this->pwdEdit->setMaxLength(10);
    this->pwdEdit->setStyleSheet("width:200px;height:30px;border:none;border-radius:10px;");
    this->pwdEdit->move(330, 150);

    this->eyeBtn1 = new QPushButton(this);
    eyeBtn1->setIcon(QIcon(":/img/eye_open.png"));
    this->eyeBtn1->move(500, 153);

    //确认密码Edit
    this->repwdEdit = new QLineEdit("", this);
    this->repwdEdit->setPlaceholderText("确认密码");
    this->repwdEdit->setEchoMode(QLineEdit::Normal);
    this->repwdEdit->setMaxLength(10);
    this->repwdEdit->setStyleSheet("width:200px;height:30px;border:none;border-radius:10px;");
    this->repwdEdit->move(330, 190);

    this->eyeBtn2 = new QPushButton(this);
    eyeBtn2->setIcon(QIcon(":/img/eye_open.png"));
    this->eyeBtn2->move(500, 193);

    //注册Btn
    this->regBtn = new QPushButton("确定", this);
    this->regBtn->setStyleSheet("width:120px;height:50px;background:purple;color:white;border:none;border-radius:10px;");
    this->regBtn->move(230, 310);

    //取消Btn
    this->escBtn = new QPushButton("取消", this);
    this->escBtn->setStyleSheet("width:120px;height:50px;background:purple;color:white;border:none;border-radius:10px;");
    this->escBtn->move(450, 310);
}

void RegisterWidget::load_data()
{

}

void RegisterWidget::init_connect()
{
    //信号链接信号
    connect(this->escBtn, SIGNAL(clicked()), this, SIGNAL(backLogin()));
    //注册按钮
    connect(regBtn, SIGNAL(clicked()), this, SLOT(doRegister()));

    connect(eyeBtn1, &QPushButton::clicked, this, &RegisterWidget::hidePwd1);

    connect(eyeBtn2, &QPushButton::clicked, this, &RegisterWidget::hidePwd2);
}

void RegisterWidget::doclear()
{
    this->userEdit->clear();
    this->nameEdit->clear();
    this->pwdEdit->clear();
    this->repwdEdit->clear();
}

void RegisterWidget::hidePwd1()
{
    if (pwdEdit->echoMode() == QLineEdit::Password)
        {
            pwdEdit->setEchoMode(QLineEdit::Normal);
            eyeBtn1->setIcon(QIcon(":/img/eye_open.png"));
        }
        else
        {
            pwdEdit->setEchoMode(QLineEdit::Password);
            eyeBtn1->setIcon(QIcon(":/img/eye_close.png"));
        }
}

void RegisterWidget::hidePwd2()
{
    if (repwdEdit->echoMode() == QLineEdit::Password)
        {
            repwdEdit->setEchoMode(QLineEdit::Normal);
            eyeBtn2->setIcon(QIcon(":/img/eye_open.png"));
        }
        else
        {
            repwdEdit->setEchoMode(QLineEdit::Password);
            eyeBtn2->setIcon(QIcon(":/img/eye_close.png"));
        }
}

void RegisterWidget::doRegister()
{
    QString user = this->userEdit->text();
    QString name = this->nameEdit->text();
    QString pwd = this->pwdEdit->text();
    QString repwd = this->repwdEdit->text();
    if(user.trimmed().isEmpty()){
        QMessageBox::warning(this, "登录界面", "账号不能为空！");
    }else if(pwd.trimmed().isEmpty()){
         QMessageBox::warning(this, "登录界面", "密码不能为空！");
    }else if(repwd.trimmed().isEmpty()){
         QMessageBox::warning(this, "登录界面", "验证码不能为空！");
    }else if(user.length() < 6 || user.length() > 12){
        QMessageBox::warning(this, "登录界面", "账号长度需在6-10之间！");
    }else if(pwd.length() < 6 || user.length() > 12){
        QMessageBox::warning(this, "登录界面", "密码长度需在6-10之间！");
    }else{
        if(pwd == repwd){
            QString md5Str = QCryptographicHash::hash(pwd.toLatin1(),QCryptographicHash::Md5).toHex();
            int res = MyController::getInstence()->doReg(user, name, md5Str);
            if(res != 0){
                QMessageBox::information(this, "注册失败", "该用户已存在！");
            }else{
                QMessageBox::information(this, "注册界面", "注册成功！");
                user = this->userEdit->text();
                pwd = this->pwdEdit->text();
                MainModel::getInstance()->insertLog("用户" + user + "注册");
                this->doclear();
                emit backLogin(user);
            }
        }else{
            QMessageBox::information(this, "注册界面", "两次密码不同！");
            this->doclear();
        }
    }
}

