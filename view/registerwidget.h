#ifndef REGISTERWIDGET_H
#define REGISTERWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QCheckBox>
#include <QList>
#include <QString>
#include "model/mainmodel.h"

class RegisterWidget : public QWidget
{
    Q_OBJECT
public:
    explicit RegisterWidget(QWidget *parent = nullptr);
    ~RegisterWidget();
    void init_control();
    void load_data();
    void init_connect();
    void doclear();

private:
    QLabel *userLabel, *nameLabel, *pwdLabel, *repwdLabel;
    QLineEdit *userEdit, *nameEdit, *pwdEdit, *repwdEdit;
    QPushButton *regBtn, *escBtn, *eyeBtn1, *eyeBtn2;

signals:
    void backLogin();
    void backLogin(QString);

public slots:
     void doRegister();
     void hidePwd1();
     void hidePwd2();
};

#endif // REGISTERWIDGET_H
