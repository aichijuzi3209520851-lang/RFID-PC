#ifndef SIDEBAR_H
#define SIDEBAR_H

#include <QWidget>
#include <QButtonGroup>
#include <QVBoxLayout>
#include <QPushButton>

class Sidebar : public QWidget
{
    Q_OBJECT
public:
    explicit Sidebar(QWidget *parent = nullptr);

signals:
    void pageChanged(int index);

private:
    QButtonGroup *m_btnGroup;
    QPushButton *createNavButton(const QString &icon, const QString &text);
};

#endif // SIDEBAR_H
