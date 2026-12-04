#include "ui/HistoryPage.h"

#include "db/DatabaseManager.h"

#include <QHeaderView>
#include <QLabel>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QTableView>
#include <QVBoxLayout>

HistoryPage::HistoryPage(QWidget *parent)
    : QWidget(parent)
{
    auto *title = new QLabel(tr("操作记录"), this);
    QFont f = title->font();
    f.setPointSize(13);
    f.setBold(true);
    title->setFont(f);

    auto *hint = new QLabel(tr("记录登录、新增、修改、删除等操作，用于追溯数据变化。"), this);
    hint->setStyleSheet(QStringLiteral("color:#6b7280;"));

    m_view = new QTableView(this);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_view->setAlternatingRowColors(true);
    m_view->horizontalHeader()->setStretchLastSection(false);

    m_model = new QSqlQueryModel(this);
    m_view->setModel(m_model);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 12, 16, 12);
    layout->addWidget(title);
    layout->addWidget(hint);
    layout->addWidget(m_view);

    refresh();
}

void HistoryPage::refresh()
{
    // 关联 User 表，直接显示操作人姓名；按时间倒序
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral(
        "SELECT h.EVENT, IFNULL(u.FULLNAME, h.USER_ID) AS OPERATOR, h.TIMESTAMP "
        "FROM History h LEFT JOIN `User` u ON h.USER_ID = u.ID "
        "ORDER BY h.TIMESTAMP DESC"));
    query.exec();

    m_model->setQuery(std::move(query));
    m_model->setHeaderData(0, Qt::Horizontal, tr("操作内容"));
    m_model->setHeaderData(1, Qt::Horizontal, tr("操作人"));
    m_model->setHeaderData(2, Qt::Horizontal, tr("时间"));

    m_view->setColumnWidth(0, 560);
    m_view->setColumnWidth(1, 120);
    m_view->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);

    emit statusMessage(tr("操作记录共 %1 条").arg(m_model->rowCount()));
}
