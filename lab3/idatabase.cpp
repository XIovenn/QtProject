#include "idatabase.h"
#include <QUuid>
#include <QDateTime>

void IDatabase::ininDatabase()
{
    database = QSqlDatabase::addDatabase("QSQLITE");  //添加SQL LITE数据库驱动
    QString aFile="D:/QtProject/lab3/lab3.db";
    database.setDatabaseName(aFile);  //设置数据库名称

    if(!database.open()){
        qDebug() << "failed to open database";
    }
    else{
        qDebug() << "open database is ok";  //打开数据库
    }
}

bool IDatabase::initPatientModel()
{
    if (patientTabModel)
        return true;   // 已初始化，直接复用

    patientTabModel = new QSqlTableModel(this, database);
    patientTabModel->setTable("patient");
    patientTabModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    patientTabModel->setSort(patientTabModel->fieldIndex("name"), Qt::AscendingOrder);

    if (!patientTabModel->select())
        return false;

    thePatientSelection = new QItemSelectionModel(patientTabModel);
    return true;
}

bool IDatabase::searchPatientModel(QString filter)
{
    patientTabModel->setFilter(filter);
    return patientTabModel->select();
}

int IDatabase::addNewPatient()
{
    int row = patientTabModel->rowCount();
    if (!patientTabModel->insertRow(row, QModelIndex()))
        return -1;

    // 使用 setData 直接精准打击
    int timeIdx = patientTabModel->fieldIndex("CREATETIMESTAMP");
    int idIdx = patientTabModel->fieldIndex("ID");

    if (timeIdx != -1) {
        patientTabModel->setData(patientTabModel->index(row, timeIdx),
        QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
    }

    if (idIdx != -1) {
        patientTabModel->setData(patientTabModel->index(row, idIdx),
        QUuid::createUuid().toString(QUuid::WithoutBraces));
    }

    // 打印排错
    qDebug() << "刚插入的行号:" << row;
    qDebug() << "该行的ID:" << patientTabModel->data(patientTabModel->index(row, idIdx)).toString();
    qDebug() << "该行的时间:" << patientTabModel->data(patientTabModel->index(row, timeIdx)).toString();

    return row;
}

bool IDatabase::deleteCurrentPatient()
{
    if (!thePatientSelection)
        return false;

    QModelIndex curIndex = thePatientSelection->currentIndex();
    if (!curIndex.isValid() || curIndex.row() < 0) {
        qDebug() << "delete: no valid selection";
        return false;
    }

    if (!patientTabModel->removeRow(curIndex.row()))
        return false;

    if (!patientTabModel->submitAll()) {
        qDebug() << "delete submitAll failed:" << patientTabModel->lastError().text();
        patientTabModel->revertAll();
        return false;
    }

    patientTabModel->select();
    return true;
}

bool IDatabase::submitPatientEdit()
{
    return patientTabModel->submitAll();
}

void IDatabase::revertPatientEdit()
{
    patientTabModel->revertAll();
    patientTabModel->select(); // 重新查询，把未提交的空行彻底清理掉
}

QString IDatabase::userLogin(QString userName, QString password)
{
    //return "loginOK";

    QSqlQuery query;  //查询出当前记录的所有字段
    query.prepare("select username,password from user where username = :USER");
    query.bindValue(":USER",userName);
    query.exec();

    if(query.first() && query.value("username").isValid()){
        QString passwd = query.value("password").toString();
        if(passwd == password){
            return "loginOK";
        }
        else{
            return "wrongPassword";
        }
    }
    else{
        qDebug() << "no such user";
        return "wrongUsername";
    }

}

IDatabase::IDatabase(QObject *parent)
    : QObject{parent}
{
    ininDatabase();
}
