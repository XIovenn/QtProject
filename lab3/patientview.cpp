#include "patientview.h"
#include "ui_patientview.h"

PatientView::PatientView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PatientView)
{
    ui->setupUi(this);
}

PatientView::~PatientView()
{
    delete ui;
}

void PatientView::on_btSearch_clicked()
{

}


void PatientView::on_btAdd_clicked()
{
    goPatientEditView();
}


void PatientView::on_btDelete_clicked()
{

}


void PatientView::on_btEdit_clicked()
{

}

