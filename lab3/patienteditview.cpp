#include "patienteditview.h"
#include "ui_patienteditview.h"
#include "idatabase.h"
#include <QSqlTableModel>

PatientEditView::PatientEditView(QWidget *parent, int index)
    : QWidget(parent)
    , ui(new Ui::PatientEditView)
{
    ui->setupUi(this);

    // 加上 this，让它随窗口自动析构
    dataMapper = new QDataWidgetMapper(this);

    QSqlTableModel *tabModel = IDatabase::getInstance().patientTabModel;
    dataMapper->setModel(tabModel);
    // 推荐用 ManualSubmit，我们自己来控制什么时候提交
    dataMapper->setSubmitPolicy(QDataWidgetMapper::ManualSubmit);

    dataMapper->addMapping(ui->dbEditID, tabModel->fieldIndex("ID"));
    dataMapper->addMapping(ui->dbEditName, tabModel->fieldIndex("NAME"));
    dataMapper->addMapping(ui->dbEditIDCard, tabModel->fieldIndex("ID_CARD"));
    dataMapper->addMapping(ui->dbSpinHeight, tabModel->fieldIndex("HEIGHT"));
    dataMapper->addMapping(ui->dbSpinWeight, tabModel->fieldIndex("WEIGHT"));
    dataMapper->addMapping(ui->dbEditMobile, tabModel->fieldIndex("MOBILEPHONE"));
    dataMapper->addMapping(ui->dbDateEditDOB, tabModel->fieldIndex("DOB"));
    dataMapper->addMapping(ui->dbComboSex, tabModel->fieldIndex("SEX"));
    dataMapper->addMapping(ui->dbCreatedTimeStamp, tabModel->fieldIndex("CREATEDTIMESTAMP"));

    // 【最关键的一行】告诉 Mapper 当前绑定的是哪一行！
    dataMapper->setCurrentIndex(index);

    ui->dbEditID->setEnabled(false);
}

PatientEditView::~PatientEditView()
{
    delete ui;
}

void PatientEditView::on_btSave_clicked()
{
    // 1. 强制把界面控件上的值更新到 QSqlTableModel 中
    dataMapper->submit();

    // 2. 把 Model 里的更改提交给数据库 (调用 IDatabase 里的 submitAll)
    if (IDatabase::getInstance().submitPatientEdit()) {
        qDebug() << "保存成功";
        emit goPreviousView(); // 发送返回信号
    } else {
        qDebug() << "保存失败:" << IDatabase::getInstance().patientTabModel->lastError().text();
    }
}

void PatientEditView::on_btCancel_clicked()
{
    // 回滚数据库模型
    IDatabase::getInstance().revertPatientEdit();

    // 返回上一页 (你的 MasterView 里应该有连接这个信号)
    emit goPreviousView();
}

