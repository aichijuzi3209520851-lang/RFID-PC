#ifndef REGISTRATIONDIALOG_H
#define REGISTRATIONDIALOG_H

#include <QComboBox>
#include <QDialog>
#include <QLineEdit>

class RegistrationDialog : public QDialog
{
    Q_OBJECT
public:
    explicit RegistrationDialog(const QString &cardId, QWidget *parent = nullptr);

    QString employeeName() const;
    QString employeeId() const;
    QString department() const;
    QString password() const;

private:
    QLineEdit *m_nameEdit;
    QLineEdit *m_idEdit;
    QComboBox *m_deptCombo;
    QLineEdit *m_pwdEdit;
    QLineEdit *m_cardLabel;
};

#endif // REGISTRATIONDIALOG_H
