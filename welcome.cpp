#include "welcome.h"
#include "ui_welcome.h"
#include "user.h"
#include"sign.h"
Welcome::Welcome(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Welcome)
{
    ui->setupUi(this);
}

Welcome::~Welcome()
{
    delete ui;
}

void Welcome::on_editB_clicked()
{
    sign dialog(/*&user,auth*/this);
    dialog.exec();
}


void Welcome::on_pushButton_4_clicked()
{
    this->reject();
}
