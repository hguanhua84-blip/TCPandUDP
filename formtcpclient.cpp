#include "formtcpclient.h"
#include "ui_formtcpclient.h"

FormTCPClient::FormTCPClient(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormTCPClient)
{
    ui->setupUi(this);
}

FormTCPClient::~FormTCPClient()
{
    delete ui;
}
