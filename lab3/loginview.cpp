#include "loginview.h"
#include "ui_loginview.h"
#include "idatabase.h"
#include <QMessageBox>

LoginView::LoginView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LoginView)
{
    ui->setupUi(this);
}

LoginView::~LoginView()
{
    delete ui;
}

void LoginView::on_btSignIn_clicked()
{
    QString status = IDatabase::getInstance().userLogin(ui->inputUserName->text(), ui->inputUserPassword->text());

    if(status == "loginOK") {
        emit loginSuccess();  // 成功，跳转
    }
    else if(status == "wrongPassword") {
        // 如果 IDatabase 返回密码错误，这里就弹窗！
        QMessageBox::warning(this, "登录失败", "密码错误！");
    }
    else if(status == "wrongUsername") {
        // 如果 IDatabase 返回账号不存在，这里也弹窗！
        QMessageBox::warning(this, "登录失败", "用户名不存在！");
    }
}