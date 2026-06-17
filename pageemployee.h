#ifndef PAGEEMPLOYEE_H
#define PAGEEMPLOYEE_H

#include <QWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QPixmap>

class PageEmployee : public QWidget
{
    Q_OBJECT
public:
    explicit PageEmployee(QWidget *parent = nullptr);

private slots:
    void onSearch();
    void onTableSelect();
    void onAdd();
    void onDelete();
    void onSave();
    void onBindCard();
    void onCapturePhoto();

private:
    void loadTable();
    void clearForm();

    QLineEdit *m_searchEdit;
    QTableWidget *m_table;

    // 编辑面板
    QLineEdit *m_nameEdit;
    QLineEdit *m_idEdit;
    QComboBox *m_deptCombo;
    QLabel *m_cardLabel;
    QLabel *m_avatarLabel;
    QPixmap m_avatarPixmap;

    QPushButton *m_addBtn;
    QPushButton *m_delBtn;
    QPushButton *m_saveBtn;
    QPushButton *m_bindBtn;

    int m_selectedRow = -1;
};

#endif // PAGEEMPLOYEE_H
