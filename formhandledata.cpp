#include "formhandledata.h"
#include "ui_formhandledata.h"

FormHandleData::FormHandleData(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormHandleData)
{
    ui->setupUi(this);
}

FormHandleData::~FormHandleData()
{
    delete ui;
}
