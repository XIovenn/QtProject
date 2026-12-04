#ifndef IDATABASE_H
#define IDATABASE_H

#include <QObject>
#include <Qtsql>
#include <QSqlDatabase>
#include <QDataWidgetMapper>

class IDatabase : public QObject
{
    Q_OBJECT
public:
    bool initPatientModel();

    bool searchPatientModel(QString filter);
    int addNewPatient();
    bool deleteCurrentPatient();
    bool submitPatientEdit();
    void revertPatientEdit();

    static IDatabase &getInstance()
    {
        static IDatabase instance; // Guaranteed to be destroyed.

        return instance; // Instantiated on first use.
    }

    QString userLogin(QString userName, QString password);

    QSqlTableModel *patientTabModel;  //建模

    QItemSelectionModel *thePatientSelection;  //选择模型



private:
    explicit IDatabase(QObject *parent = nullptr);
    IDatabase(IDatabase const&)               = delete;
    void operator=(IDatabase const&)  = delete;

    QSqlDatabase database;

    void ininDatabase();


signals:

private:


};

#endif // IDATABASE_H
