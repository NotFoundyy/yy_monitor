#include "loginwidget.h"
#include "registerwidget.h"
#include "control/mycontroller.h"
#include <QIcon>
#include <QPalette>
#include <QBrush>
#include <QMessageBox>
#include <QPainter>
#include <QList>
#include "sqlite3.h"
#include <QDebug>
#include <QCryptographicHash>

LoginWidget::LoginWidget(QWidget *parent) : QWidget(parent)
{
    //窗口设置
    this->setWindowIcon(QIcon("../img/icon.png"));
    this->setWindowTitle("登录界面");
    this->resize(780,450);
    //背景图
    QPalette palet(palette());
    QPixmap pixmap("../img/back.png");
    palet.setBrush(QPalette::Background,QBrush(pixmap));
    this->setPalette(palet);
    //静态控件加载
    this->init_control();
    //注册对象
    this->r = new RegisterWidget();
    //数据加载
    this->codeNum = "0000";
    //创建动态控件
    //加载链接
    this->init_connect();
}

LoginWidget::~LoginWidget()
{

}

void LoginWidget::init_control()
{
    this->userLabel = new QLabel("用户名",this);
    this->userLabel->setStyleSheet("font-size:24px;color:black;");
    this->userLabel->setGeometry(230, 60, 100, 50);

    this->pwdLabel = new QLabel("密  码",this);
    this->pwdLabel->setStyleSheet("font-size:24px;color:black;");
    this->pwdLabel->setGeometry(230, 130, 100, 50);

    this->regLabel = new QLabel("验证码",this);
    this->regLabel->setStyleSheet("font-size:24px;color:black;");
    this->regLabel->setGeometry(230, 200, 100, 50);

    this->userEdit = new QLineEdit("", this);
    this->userEdit->setPlaceholderText("请输入用户名");
    this->userEdit->setMaxLength(10);
    this->userEdit->setStyleSheet("font-size:18px;width:200px;height:50px;border:none;border-radius:10px;");
    this->userEdit->move(350, 60);

    this->pwdEdit = new QLineEdit("", this);
    this->pwdEdit->setPlaceholderText("请输入密码");
    this->pwdEdit->setEchoMode(QLineEdit::Normal);
    this->pwdEdit->setMaxLength(10);
    this->pwdEdit->setStyleSheet("font-size:18px;width:200px;height:50px;border:none;border-radius:10px;");
    this->pwdEdit->move(350, 130);

    this->eyeBtn = new QPushButton(this);
    eyeBtn->setIcon(QIcon(":/img/eye_open.png"));
    this->eyeBtn->move(510, 145);

    this->regEdit = new QLineEdit(this->codeNum, this);
    this->regEdit->setPlaceholderText("请输入验证码");
    this->regEdit->setMaxLength(4);
    this->regEdit->setStyleSheet("font-size:18px;width:100px;height:50px;border:none;border-radius:10px;");
    this->regEdit->setObjectName("regEdit");
    this->regEdit->move(350, 200);

    // 创建验证码图片显示区域
    this->codeImageLabel = new QLabel(this);
    this->codeImageLabel->setGeometry(470, 200, 100, 50);
    this->codeImageLabel->setAlignment(Qt::AlignCenter);
    this->codeImageLabel->setStyleSheet("border: 1px solid black; border-radius: 10px;");

    this->codeBtn = new QPushButton("刷新验证码", this);
    this->codeBtn->setStyleSheet("width:100px;height:50px;background:white;color:black;border:none;border-radius:10px;");
    this->codeBtn->move(580, 200);

    this->loginBtn = new QPushButton("登录", this);
    this->loginBtn->setStyleSheet("width:120px;height:50px;background:purple;color:white;border:none;border-radius:10px;");
    this->loginBtn->move(180, 310);

    this->regBtn = new QPushButton("注册", this);
    this->regBtn->setStyleSheet("width:120px;height:50px;background:purple;color:white;border:none;border-radius:10px;");
    this->regBtn->move(330, 310);

    //退出Btn
    this->quitBtn = new QPushButton("返回", this);
    this->quitBtn->setStyleSheet("width:120px;height:50px;background:purple;color:white;border:none;border-radius:10px;");
    this->quitBtn->move(480, 310);
}


void LoginWidget::load_data()
{

}

void LoginWidget::init_connect()
{   //登录按钮      点击信号    登录界面    执行登录函数
    //connect(this->loginBtn, SIGNAL(clicked()), this, SLOT(doLogin()));
    connect(loginBtn, &QPushButton::clicked, this, &LoginWidget::doLogin);
    //注册按钮      点击信号    注册界面
    connect(this->regBtn, SIGNAL(clicked()), this, SLOT(doRegister()));
    //验证码按钮      点击信号    刷新验证码
    //connect(this->codeBtn, SIGNAL(clicked()), this, SLOT(codeAction()));
    //返回主界面
    //connect(this->r, &RegistWidget::backLogin, this, &LoginWidget::showSelf);
    //无参信号槽函数
    connect(this->r, SIGNAL(backLogin()), this, SLOT(showSelf()));
    //有参信号槽函数
    connect(this->r, SIGNAL(backLogin(QString)), this, SLOT(showSelf(QString)));

    connect(eyeBtn, &QPushButton::clicked, this, &LoginWidget::hidePwd);

    connect(this->quitBtn, SIGNAL(clicked()), this, SIGNAL(backMain()));

    // 生成验证码图片并显示
    QString captcha = generateCaptchaImage();
    this->codeNum = captcha;

    // 绑定刷新按钮点击事件
    connect(this->codeBtn, &QPushButton::clicked, this, [this]() {
        this->codeNum = generateCaptchaImage(); // 刷新验证码
    });
}

void LoginWidget::doClear()
{
    this->userEdit->clear();
    this->pwdEdit->clear();
    this->regEdit->clear();
    this->codeNum = generateCaptchaImage(); // 刷新验证码
}

void LoginWidget::doLogin()
{
    QString user = this->userEdit->text();
    QString pwd = this->pwdEdit->text();
    QString num = this->regEdit->text();

    if (user.trimmed().isEmpty()) {
        QMessageBox::warning(this, "登录界面", "账号不能为空！");
    } else if (pwd.trimmed().isEmpty()) {
        QMessageBox::warning(this, "登录界面", "密码不能为空！");
    } else if (num.trimmed().isEmpty()) {
        QMessageBox::warning(this, "登录界面", "验证码不能为空！");
    } else if (num != this->codeNum) {  // 验证验证码是否正确
        QMessageBox::warning(this, "登录界面", "验证码错误！");
        this->codeNum = generateCaptchaImage(); // 刷新验证码
    } else if (user.length() < 6 || user.length() > 10) {
        QMessageBox::warning(this, "登录界面", "账号长度需在6-10之间！");
    } else if (pwd.length() < 6 || pwd.length() > 10) {
        QMessageBox::warning(this, "登录界面", "密码长度需在6-10之间！");
    } else {
        // 继续登录逻辑
        sqlite3* pdb = nullptr;
        int res = sqlite3_open("monitor.db", &pdb);
        qDebug() << res;
        if (res != SQLITE_OK) {
            QMessageBox::warning(this, "登录界面", "数据库链接异常！");
            return;
        }
        QString md5Str = QCryptographicHash::hash(pwd.toLatin1(), QCryptographicHash::Md5).toHex();
        qDebug() << user << ";" << md5Str;
        res = MyController::getInstence()->doLogin(user, md5Str);
        if (res != 0) {
            QMessageBox::information(this, "登录失败", "用户名或密码错误");
            this->codeNum = generateCaptchaImage(); // 刷新验证码
        } else {
            QMessageBox::information(this, "登录成功", "欢迎您" + user);
            MainModel::getInstance()->insertLog("用户" + user + "登录");
            this->backMain(user);
            this->onLoginSuccess();
            doClear();
        }
    }
}

void LoginWidget::doRegister()
{
    this->hide();
    this->r->show();
}

void LoginWidget::showSelf()
{
    this->r->close();
    this->show();
}

void LoginWidget::showSelf(QString name)
{
    this->userEdit->setText(name);  //设置用户名到编辑框
    this->showSelf();
}

void LoginWidget::hidePwd()
{
    if (pwdEdit->echoMode() == QLineEdit::Password)
        {
            pwdEdit->setEchoMode(QLineEdit::Normal);
            eyeBtn->setIcon(QIcon(":/img/eye_open.png"));
        }
        else
        {
            pwdEdit->setEchoMode(QLineEdit::Password);
            eyeBtn->setIcon(QIcon(":/img/eye_close.png"));
        }
}

// LoginWidget 登录成功回调
void LoginWidget::onLoginSuccess()
{
    // 在登录成功后发出信号，MainWidget 会接收到这个信号
    emit loginSuccess();
}

QString LoginWidget::generateCaptchaImage()
{
    // 生成随机验证码字符
    QString captcha = QString::number(qrand() % 9000 + 1000); // 生成4位数字验证码
    QPixmap pixmap(100, 50); // 增加图片宽度，确保容纳验证码字符
    pixmap.fill(Qt::white); // 背景填充为白色

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing); // 开启抗锯齿，提升图像质量

    // 绘制干扰线条
    for (int i = 0; i < 5; ++i) {
        int x1 = qrand() % pixmap.width();
        int y1 = qrand() % pixmap.height();
        int x2 = qrand() % pixmap.width();
        int y2 = qrand() % pixmap.height();
        painter.setPen(QPen(QColor(qrand() % 255, qrand() % 255, qrand() % 255), 1));
        painter.drawLine(x1, y1, x2, y2);
    }

    // 绘制噪点（随机的灰色点）
    for (int i = 0; i < 100; ++i) {
        int x = qrand() % pixmap.width();
        int y = qrand() % pixmap.height();
        painter.setPen(QPen(Qt::gray));
        painter.drawPoint(x, y);
    }

    // 设置字符的随机风格（包括旋转、缩放、倾斜）
    QFont font("Arial", 16);
    painter.setFont(font);

    // 固定的字符间隔
    int charSpacing = 20;  // 每个字符之间的间隔
    int startX = (pixmap.width() - (captcha.length() * charSpacing)) / 2;  // 计算起始X坐标，使字符居中

    // 在计算好的起始X坐标上绘制每个字符
    for (int i = 0; i < captcha.length(); ++i) {
        // 随机旋转角度
        int angle = qrand() % 30 - 15; // 随机旋转角度在-15到15之间
        QTransform transform;
        transform.rotate(angle);

        // 随机拉伸字符
        float scaleX = 1.0f + (qrand() % 5) * 0.1f; // 横向拉伸
        float scaleY = 1.0f + (qrand() % 5) * 0.1f; // 纵向拉伸
        transform.scale(scaleX, scaleY);

        painter.setTransform(transform);

        // 设置字符颜色
        painter.setPen(QPen(QColor(qrand() % 255, qrand() % 255, qrand() % 255), 2));

        // 计算每个字符的实际位置
        int x = startX + i * charSpacing;  // 使用固定间隔来计算X位置
        int y = qrand() % 10 + 30;         // 随机Y位置偏移

        painter.drawText(x, y, QString(captcha[i]));
    }

    painter.end();

    // 显示生成的验证码图片
    this->codeImageLabel->setPixmap(pixmap);
    return captcha;
}


void LoginWidget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.drawPixmap(this->rect(), QPixmap("../img/back.png").scaled(this->size()));
}

