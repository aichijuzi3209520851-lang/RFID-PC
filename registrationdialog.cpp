#include "registrationdialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

RegistrationDialog::RegistrationDialog(const QString &cardId, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(QString::fromUtf8("新卡登记"));
    setMinimumWidth(380);
    setStyleSheet(
        "QDialog { background-color: #1e293b; color: #e2e8f0; }"
        "QLabel { color: #94a3b8; }"
        "QLineEdit, QComboBox { background-color: #0f172a; color: #e2e8f0; "
        "border: 1px solid #334155; border-radius: 4px; padding: 6px; }"
        "QLineEdit:focus, QComboBox:focus { border-color: #06b6d4; }"
        "QPushButton { background-color: #06b6d4; color: #0f172a; "
        "border: none; border-radius: 4px; padding: 8px 20px; font-weight: bold; }"
        "QPushButton:hover { background-color: #22d3ee; }"
        "QPushButton:pressed { background-color: #0891b2; }"
    );

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 20, 24, 20);
    mainLayout->setSpacing(16);

    auto *titleLabel = new QLabel(QString::fromUtf8("检测到未登记的卡片，请登记员工信息"));
    titleLabel->setStyleSheet("color: #f59e0b; font-weight: bold; font-size: 13px;");
    mainLayout->addWidget(titleLabel);

    auto *cardLayout = new QHBoxLayout;
    cardLayout->addWidget(new QLabel(QString::fromUtf8("卡号：")));
    m_cardLabel = new QLineEdit(cardId);
    m_cardLabel->setReadOnly(true);
    m_cardLabel->setStyleSheet(
        "background-color: #0f172a; color: #06b6d4; border: 1px solid #334155; "
        "border-radius: 4px; padding: 6px; font-weight: bold;");
    cardLayout->addWidget(m_cardLabel);
    mainLayout->addLayout(cardLayout);

    auto *formLayout = new QFormLayout;
    formLayout->setSpacing(10);

    m_nameEdit = new QLineEdit;
    m_nameEdit->setPlaceholderText(QString::fromUtf8("请输入员工姓名"));
    formLayout->addRow(QString::fromUtf8("姓名"), m_nameEdit);

    m_idEdit = new QLineEdit;
    m_idEdit->setPlaceholderText(QString::fromUtf8("请输入工号"));
    formLayout->addRow(QString::fromUtf8("工号"), m_idEdit);

    m_deptCombo = new QComboBox;
    m_deptCombo->addItems({QString::fromUtf8("技术部"),
                           QString::fromUtf8("市场部"),
                           QString::fromUtf8("财务部"),
                           QString::fromUtf8("人事部"),
                           QString::fromUtf8("销售部"),
                           QString::fromUtf8("行政部")});
    formLayout->addRow(QString::fromUtf8("部门"), m_deptCombo);

    m_pwdEdit = new QLineEdit;
    m_pwdEdit->setPlaceholderText(QString::fromUtf8("可选"));
    m_pwdEdit->setEchoMode(QLineEdit::Password);
    formLayout->addRow(QString::fromUtf8("密码"), m_pwdEdit);

    mainLayout->addLayout(formLayout);

    auto *btnBox = new QDialogButtonBox;
    auto *confirmBtn = btnBox->addButton(QString::fromUtf8("确认登记"), QDialogButtonBox::AcceptRole);
    auto *cancelBtn = btnBox->addButton(QString::fromUtf8("取消"), QDialogButtonBox::RejectRole);
    confirmBtn->setObjectName("successBtn");
    cancelBtn->setObjectName("dangerBtn");
    mainLayout->addWidget(btnBox);

    connect(btnBox, &QDialogButtonBox::accepted, this, [this]() {
        if (m_nameEdit->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, QString::fromUtf8("提示"),
                                 QString::fromUtf8("请输入员工姓名"));
            return;
        }
        if (m_idEdit->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, QString::fromUtf8("提示"),
                                 QString::fromUtf8("请输入工号"));
            return;
        }
        accept();
    });
    connect(btnBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

QString RegistrationDialog::employeeName() const
{
    return m_nameEdit->text().trimmed();
}

QString RegistrationDialog::employeeId() const
{
    return m_idEdit->text().trimmed();
}

QString RegistrationDialog::department() const
{
    return m_deptCombo->currentText();
}

QString RegistrationDialog::password() const
{
    return m_pwdEdit->text();
}
