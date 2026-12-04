#ifndef DOCTORPAGE_H
#define DOCTORPAGE_H

#include <QWidget>

class QComboBox;
class QSqlQueryModel;
class QTableView;

/**
 * 医生管理页（选做）：按科室筛选，用 QSqlQuery 联表查询显示医生与所属科室。
 */
class DoctorPage : public QWidget
{
    Q_OBJECT

public:
    explicit DoctorPage(QWidget *parent = nullptr);

    void refresh();

signals:
    void statusMessage(const QString &message);

private slots:
    void onDepartmentChanged();

private:
    void loadDepartments();

    QComboBox *m_departmentBox = nullptr;
    QSqlQueryModel *m_model = nullptr;
    QTableView *m_view = nullptr;
};

#endif // DOCTORPAGE_H
