#include "ui/DoctorPage.h"

#include "db/DatabaseManager.h"

#include <QComboBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QTableView>
#include <QVBoxLayout>

DoctorPage::DoctorPage(QWidget *parent)
    : QWidget(parent)
{
    auto *title = new QLabel(tr("医生信息管理"), this);
    QFont f = title->font();
    f.setPointSize(13);
    f.setBold(true);
    title->setFont(f);

    m_departmentBox = new QComboBox(this);
    m_departmentBox->setMinimumWidth(160);

    auto *topLayout = new QHBoxLayout;
    topLayout->addWidget(title);
    topLayout->addSpacing(12);
    topLayout->addWidget(new QLabel(tr("科室："), this));
    topLayout->addWidget(m_departmentBox);
    topLayout->addStretch();

    m_view = new QTableView(this);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_view->setAlternatingRowColors(true);
    m_view->horizontalHeader()->setStretchLastSection(true);

    m_model = new QSqlQueryModel(this);
    m_view->setModel(m_model);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 12, 16, 12);
    layout->addLayout(topLayout);
    layout->addWidget(m_view);

    loadDepartments();
    connect(m_departmentBox, &QComboBox::currentIndexChanged,
            this, &DoctorPage::onDepartmentChanged);
}

void DoctorPage::loadDepartments()
{
    m_departmentBox->clear();
    m_departmentBox->addItem(tr("全部科室"), QString());

    QSqlQuery query(DatabaseManager::instance().database());
    query.exec(QStringLiteral("SELECT ID, NAME FROM Department ORDER BY NAME"));
    while (query.next())
        m_departmentBox->addItem(query.value(1).toString(), query.value(0).toString());

    refresh();
}

void DoctorPage::refresh()
{
    const QString departmentId = m_departmentBox->currentData().toString();

    QSqlQuery query(DatabaseManager::instance().database());
    if (departmentId.isEmpty()) {
        query.prepare(QStringLiteral(
            "SELECT d.EMPLOYEE_NO, d.NAME, IFNULL(p.NAME, '未分配') AS DEPARTMENT "
            "FROM Doctor d LEFT JOIN Department p ON d.DEPARTMENT_ID = p.ID "
            "ORDER BY p.NAME, d.NAME"));
    } else {
        query.prepare(QStringLiteral(
            "SELECT d.EMPLOYEE_NO, d.NAME, p.NAME AS DEPARTMENT "
            "FROM Doctor d LEFT JOIN Department p ON d.DEPARTMENT_ID = p.ID "
            "WHERE d.DEPARTMENT_ID = ? ORDER BY d.NAME"));
        query.addBindValue(departmentId);
    }
    query.exec();

    m_model->setQuery(std::move(query));
    m_model->setHeaderData(0, Qt::Horizontal, tr("工号"));
    m_model->setHeaderData(1, Qt::Horizontal, tr("姓名"));
    m_model->setHeaderData(2, Qt::Horizontal, tr("所属科室"));
    m_view->setColumnWidth(0, 110);
    m_view->setColumnWidth(1, 140);
    m_view->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);

    emit statusMessage(tr("共 %1 位医生").arg(m_model->rowCount()));
}

void DoctorPage::onDepartmentChanged()
{
    refresh();
}
