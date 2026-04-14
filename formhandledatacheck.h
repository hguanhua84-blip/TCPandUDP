#ifndef FORMHANDLEDATACHECK_H
#define FORMHANDLEDATACHECK_H

#include <QWidget>

namespace Ui {
class FormHandleDataCheck;
}

class FormHandleDataCheck : public QWidget
{
    Q_OBJECT

public:
    explicit FormHandleDataCheck(QWidget *parent = nullptr);
    ~FormHandleDataCheck();

private:
    Ui::FormHandleDataCheck *ui;
};

#endif // FORMHANDLEDATACHECK_H
