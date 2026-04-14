#include "formhandledatacheck.h"
#include "ui_formhandledatacheck.h"

FormHandleDataCheck::FormHandleDataCheck(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormHandleDataCheck)
{
    ui->setupUi(this);
}

FormHandleDataCheck::~FormHandleDataCheck()
{
    delete ui;
}
