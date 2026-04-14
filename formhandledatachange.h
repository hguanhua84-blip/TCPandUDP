#ifndef FORMHANDLEDATACHANGE_H
#define FORMHANDLEDATACHANGE_H

#include <QWidget>

namespace Ui {
class FormHandleDataChange;
}

class FormHandleDataChange : public QWidget
{
    Q_OBJECT

public:
    explicit FormHandleDataChange(QWidget *parent = nullptr);
    ~FormHandleDataChange();

private:
    Ui::FormHandleDataChange *ui;
};

#endif // FORMHANDLEDATACHANGE_H
