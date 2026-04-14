#ifndef FORMTCPCLIENT_H
#define FORMTCPCLIENT_H

#include <QWidget>

namespace Ui {
class FormTCPClient;
}

class FormTCPClient : public QWidget
{
    Q_OBJECT

public:
    explicit FormTCPClient(QWidget *parent = nullptr);
    ~FormTCPClient();

private:
    Ui::FormTCPClient *ui;
};

#endif // FORMTCPCLIENT_H
