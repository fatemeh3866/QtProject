#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_signButton_clicked();

    void on_logButton_clicked();

private:
    Ui::MainWindow *ui;
   // std::vector<User> user;
};
#endif // MAINWINDOW_H
