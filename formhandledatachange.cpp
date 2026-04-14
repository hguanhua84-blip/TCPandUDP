#include "formhandledatachange.h"
#include "ui_formhandledatachange.h"

FormHandleDataChange::FormHandleDataChange(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormHandleDataChange)
{
    ui->setupUi(this);
}

FormHandleDataChange::~FormHandleDataChange()
{
    delete ui;
}
