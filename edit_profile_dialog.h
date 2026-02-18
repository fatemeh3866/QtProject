#ifndef EDIT_PROFILE_DIALOG_H
#define EDIT_PROFILE_DIALOG_H

#include <QDialog>

class QLineEdit;

class EditProfileDialog : public QDialog {
    Q_OBJECT
public:
    explicit EditProfileDialog(QWidget* parent = nullptr);

private slots:
    void onSave();

private:
    void load();

    QLineEdit* m_name = nullptr;
    QLineEdit* m_phone = nullptr;
    QLineEdit* m_username = nullptr;
    QLineEdit* m_email = nullptr;
    QLineEdit* m_newPass = nullptr;

    QString m_oldPhone;
};

#endif
