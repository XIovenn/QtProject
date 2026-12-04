#include "masterview.h"
#include "ui_masterview.h"
#include <QDebug>
#include "idatabase.h"

MasterView::MasterView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MasterView)
{
    ui->setupUi(this);

    this->setWindowFlag(Qt::FramelessWindowHint);

    goLoginView();

    IDatabase::getInstance();
}

MasterView::~MasterView()
{
    delete ui;

}

void MasterView::goLoginView()
{
    qDebug()<<"goLoginView";

    loginView = new LoginView(this);

    pushWidgetToStackView(loginView);

    connect(loginView, SIGNAL(loginSuccess()),this,SLOT(goWelcomeView()));
}


void MasterView::goWelcomeView()
{
    qDebug()<<"goWelcomeView";

    welcomeView = new WelcomeView(this);

    pushWidgetToStackView(welcomeView);

    connect(welcomeView,SIGNAL(goDoctorView()),this,SLOT(goDoctorView()));
    connect(welcomeView,SIGNAL(goDepartmentView()),this,SLOT(goDepartmentView()));
    connect(welcomeView,SIGNAL(goPatientView()),this,SLOT(goPatientView()));
}

void MasterView::goDoctorView()
{
    qDebug()<<"goDocterView";

    doctorView = new DoctorView(this);

    pushWidgetToStackView(doctorView);
}

void MasterView::goDepartmentView()
{
    qDebug()<<"goDepartmentView";

    departmentView = new DepartmentView(this);

    pushWidgetToStackView(departmentView);
}

void MasterView::goPatientView()
{
    qDebug()<<"goPatientView";

    patientView = new PatientView(this);

    pushWidgetToStackView(patientView);

    connect(patientView,SIGNAL(goPatientEditView(int)),this,SLOT(goPatientEditView(int)));
}

void MasterView::goPatientEditView(int rowNo)
{
    qDebug()<<"goPatientEditView";

    patientEditView = new PatientEditView(this,rowNo);

    pushWidgetToStackView(patientEditView);

    connect(patientEditView,SIGNAL(goPreviousView()),this,SLOT(goPreviousView()));
}

void MasterView::goPreviousView()
{
    int count = ui->stackedWidget->count();
    if (count <= 1)
        return;

    QWidget *widget = ui->stackedWidget->widget(count - 1);
    if (!widget)
        return;

    ui->stackedWidget->setCurrentIndex(count - 2);

    QWidget *current = ui->stackedWidget->currentWidget();
    if (current)
        ui->labelTitle->setText(current->windowTitle());

    ui->stackedWidget->removeWidget(widget);
    widget->deleteLater();   // 不要立即 delete
}

void MasterView::pushWidgetToStackView(QWidget *widget)
{
    ui->stackedWidget->addWidget(widget);
    int count = ui->stackedWidget->count();
    ui->stackedWidget->setCurrentIndex(count -1);  //显示最新加入的view
    ui->labelTitle->setText(widget->windowTitle());
}


void MasterView::on_btBack_clicked()
{
    goPreviousView();
}


void MasterView::on_stackedWidget_currentChanged(int arg1)
{
    int count = ui->stackedWidget->count();

    QWidget *cur = ui->stackedWidget->currentWidget();
    if (!cur) return;
    QString title = cur->windowTitle();

    if(count>1){
        ui->btBack->setEnabled(true);
    }
    else{
        ui->btBack->setEnabled(false);
    }

    if(title =="欢迎"){
        ui->btLogout->setEnabled(true);
        ui->btBack->setEnabled(false);
    }
    else
        ui->btLogout->setEnabled(false);
}


void MasterView::on_btLogout_clicked()
{
    goPreviousView();
}

