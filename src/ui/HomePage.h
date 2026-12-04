#ifndef HOMEPAGE_H
#define HOMEPAGE_H

#include <QWidget>

/**
 * 首页：三个功能入口（患者管理 / 医生管理 / 操作记录）。
 */
class HomePage : public QWidget
{
    Q_OBJECT

public:
    explicit HomePage(QWidget *parent = nullptr);

signals:
    void patientRequested();
    void doctorRequested();
    void historyRequested();
};

#endif // HOMEPAGE_H
