#ifndef FORGOT_H
#define FORGOT_H

#include <QDialog>

namespace Ui {
class Forgot;
}

class Forgot : public QDialog
{
    Q_OBJECT

public:
    explicit Forgot(QWidget *parent = nullptr);
    ~Forgot();
    bool changepassword(QString phone,QString newpass);

private slots:
    void on_okButton_clicked();

    void on_cancelButton_clicked();

private:
    Ui::Forgot *ui;
};

#endif // FORGOT_H
