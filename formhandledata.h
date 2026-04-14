#ifndef FORMHANDLEDATA_H
#define FORMHANDLEDATA_H

#include <QWidget>

namespace Ui {
class FormHandleData;
}

class FormHandleData : public QWidget
{
    Q_OBJECT

public:
    explicit FormHandleData(QWidget *parent = nullptr);
    ~FormHandleData();



private:
    Ui::FormHandleData *ui;
};

#endif // FORMHANDLEDATA_H
