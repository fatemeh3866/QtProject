#ifndef WELCOME_H
#define WELCOME_H

#include <QDialog>

namespace Ui {
class Welcome;
}

class Welcome : public QDialog
{
    Q_OBJECT

public:
    explicit Welcome(QWidget *parent = nullptr);
    ~Welcome();

private slots:
    void on_editB_clicked();

    void on_pushButton_4_clicked();

private:
    Ui::Welcome *ui;
};

#endif // WELCOME_H
