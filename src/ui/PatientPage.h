#ifndef PATIENTPAGE_H
#define PATIENTPAGE_H

#include <QWidget>

class QLabel;
class QLineEdit;
class QSqlQueryModel;
class QSqlTableModel;
class QTableView;

/**
 * 患者管理页：列表显示、查询、新增、修改、删除。
 * 列表用 QSqlTableModel + QTableView（支持自定义代理就地编辑），
 * 查询用 QSqlQuery 预编译语句 + QSqlQueryModel（通用查询）。
 */
class PatientPage : public QWidget
{
    Q_OBJECT

public:
    explicit PatientPage(const QString &userId, QWidget *parent = nullptr);

    void refresh();

signals:
    void goHome();
    void statusMessage(const QString &message);

private slots:
    void onSearch();
    void onResetSearch();
    void onAdd();
    void onEdit();
    void onRemove();
    void onCurrentRowChanged();

private:
    void setupModel();
    void applyHeaderTitles();
    void updateCountLabel();
    QString currentPatientId() const;

    QString m_userId;
    QSqlTableModel *m_model = nullptr;
    QSqlQueryModel *m_queryModel = nullptr;
    QTableView *m_view = nullptr;
    QLineEdit *m_searchEdit = nullptr;
    QLabel *m_countLabel = nullptr;
    bool m_showingQueryResult = false;
};

#endif // PATIENTPAGE_H
