#include "ui/PatientPage.h"

#include "db/DatabaseManager.h"
#include "ui/Delegates.h"
#include "ui/PatientDialog.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QSqlRecord>
#include <QSqlTableModel>
#include <QTableView>
#include <QUuid>
#include <QVBoxLayout>

namespace {
// Patient 表字段顺序，供表头与查询复用
const char *const kColumnTitles[] = {
    "编号", "身份证号", "姓名", "性别", "出生日期",
    "身高(cm)", "体重(kg)", "手机号码", "年龄", "建档时间"
};
constexpr int kColumnCount = 10;
} // namespace

PatientPage::PatientPage(const QString &userId, QWidget *parent)
    : QWidget(parent), m_userId(userId)
{
    // ---------------- 顶部：标题 + 搜索栏 ----------------
    auto *title = new QLabel(tr("患者信息管理"), this);
    QFont f = title->font();
    f.setPointSize(13);
    f.setBold(true);
    title->setFont(f);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(tr("输入姓名 / 身份证号 / 手机号查询"));
    m_searchEdit->setClearButtonEnabled(true);
    m_searchEdit->setMinimumWidth(260);

    auto *searchButton = new QPushButton(tr("查询"), this);
    auto *resetButton = new QPushButton(tr("显示全部"), this);
    auto *addButton = new QPushButton(tr("添加"), this);
    auto *editButton = new QPushButton(tr("修改"), this);
    auto *removeButton = new QPushButton(tr("删除"), this);

    auto *topLayout = new QHBoxLayout;
    topLayout->addWidget(title);
    topLayout->addSpacing(12);
    topLayout->addWidget(m_searchEdit);
    topLayout->addWidget(searchButton);
    topLayout->addWidget(resetButton);
    topLayout->addStretch();
    topLayout->addWidget(addButton);
    topLayout->addWidget(editButton);
    topLayout->addWidget(removeButton);

    // ---------------- 中部：表格 ----------------
    m_view = new QTableView(this);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setSelectionMode(QAbstractItemView::SingleSelection);
    m_view->setAlternatingRowColors(true);
    m_view->setSortingEnabled(true);
    m_view->horizontalHeader()->setStretchLastSection(true);
    m_view->verticalHeader()->setDefaultSectionSize(26);

    m_countLabel = new QLabel(this);
    m_countLabel->setStyleSheet(QStringLiteral("color:#6b7280;"));

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 12, 16, 12);
    layout->addLayout(topLayout);
    layout->addWidget(m_view);
    layout->addWidget(m_countLabel);

    setupModel();

    connect(searchButton, &QPushButton::clicked, this, &PatientPage::onSearch);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &PatientPage::onSearch);
    connect(resetButton, &QPushButton::clicked, this, &PatientPage::onResetSearch);
    connect(addButton, &QPushButton::clicked, this, &PatientPage::onAdd);
    connect(editButton, &QPushButton::clicked, this, &PatientPage::onEdit);
    connect(removeButton, &QPushButton::clicked, this, &PatientPage::onRemove);
    connect(m_view->selectionModel(), &QItemSelectionModel::currentRowChanged,
            this, &PatientPage::onCurrentRowChanged);
}

void PatientPage::setupModel()
{
    m_model = new QSqlTableModel(this, DatabaseManager::instance().database());
    m_model->setTable(QStringLiteral("Patient"));
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    m_model->select();
    m_model->setSort(2, Qt::AscendingOrder);   // 默认按姓名排序

    m_queryModel = new QSqlQueryModel(this);

    m_view->setModel(m_model);
    m_view->setItemDelegateForColumn(3, new SexDelegate(this));               // 性别
    m_view->setItemDelegateForColumn(4, new DateDelegate(this));              // 出生日期
    m_view->setItemDelegateForColumn(5, new DoubleDelegate(50, 250, this));   // 身高
    m_view->setItemDelegateForColumn(6, new DoubleDelegate(10, 300, this));   // 体重
    applyHeaderTitles();
    updateCountLabel();
}

void PatientPage::applyHeaderTitles()
{
    QAbstractItemModel *model = m_view->model();
    for (int i = 0; i < kColumnCount; ++i)
        model->setHeaderData(i, Qt::Horizontal, QString::fromUtf8(kColumnTitles[i]));
    m_view->setColumnHidden(0, true);                  // 隐藏内部 UUID
    m_view->setColumnWidth(1, 170);
    m_view->setColumnWidth(2, 80);
}

void PatientPage::updateCountLabel()
{
    const int rows = m_view->model() ? m_view->model()->rowCount() : 0;
    m_countLabel->setText(m_showingQueryResult
                              ? tr("查询结果：共 %1 条记录").arg(rows)
                              : tr("患者总数：共 %1 条记录").arg(rows));
}

void PatientPage::refresh()
{
    m_showingQueryResult = false;
    m_view->setModel(m_model);
    m_view->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
    m_model->select();
    applyHeaderTitles();
    updateCountLabel();
}

QString PatientPage::currentPatientId() const
{
    const QModelIndex index = m_view->currentIndex();
    if (!index.isValid())
        return QString();
    return m_view->model()->index(index.row(), 0).data().toString();
}

void PatientPage::onSearch()
{
    const QString keyword = m_searchEdit->text().trimmed();
    if (keyword.isEmpty()) {
        onResetSearch();
        return;
    }

    // 通用查询：QSqlQuery 预编译 + 参数绑定，避免拼接 SQL
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral(
        "SELECT ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE, CREATEDTIMESTAMP "
        "FROM Patient "
        "WHERE NAME LIKE ? OR ID_CARD LIKE ? OR MOBILEPHONE LIKE ? "
        "ORDER BY NAME"));
    const QString pattern = QStringLiteral("%%1%").arg(keyword);
    query.addBindValue(pattern);
    query.addBindValue(pattern);
    query.addBindValue(pattern);

    if (!query.exec()) {
        emit statusMessage(tr("查询失败：%1").arg(query.lastError().text()));
        return;
    }

    m_queryModel->setQuery(std::move(query));
    m_showingQueryResult = true;
    m_view->setModel(m_queryModel);
    m_view->setEditTriggers(QAbstractItemView::NoEditTriggers);   // 查询结果只读
    applyHeaderTitles();
    updateCountLabel();

    const int rows = m_queryModel->rowCount();
    emit statusMessage(rows > 0 ? tr("查询“%1”，匹配 %2 条记录").arg(keyword).arg(rows)
                                : tr("未找到与“%1”匹配的患者记录").arg(keyword));
    if (rows == 0)
        QMessageBox::information(this, tr("查询结果"), tr("未找到符合条件的患者记录。"));
}

void PatientPage::onResetSearch()
{
    m_searchEdit->clear();
    refresh();
    emit statusMessage(tr("已显示全部患者记录"));
}

void PatientPage::onAdd()
{
    PatientDialog dialog(this);
    dialog.setEditMode(false);
    if (dialog.exec() != QDialog::Accepted)
        return;

    const QVariantMap data = dialog.patient();

    // 身份证号唯一性预检查，给出比数据库报错更友好的提示
    QSqlQuery check(DatabaseManager::instance().database());
    check.prepare(QStringLiteral("SELECT COUNT(*) FROM Patient WHERE ID_CARD = ?"));
    check.addBindValue(data.value(QStringLiteral("ID_CARD")));
    if (check.exec() && check.next() && check.value(0).toInt() > 0) {
        QMessageBox::warning(this, tr("添加失败"),
                             tr("身份证号 %1 已存在，不能重复建档。")
                                 .arg(data.value(QStringLiteral("ID_CARD")).toString()));
        return;
    }

    QSqlQuery insert(DatabaseManager::instance().database());
    insert.prepare(QStringLiteral(
        "INSERT INTO Patient (ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)"));
    insert.addBindValue(QUuid::createUuid().toString(QUuid::WithoutBraces).remove('-'));
    insert.addBindValue(data.value(QStringLiteral("ID_CARD")));
    insert.addBindValue(data.value(QStringLiteral("NAME")));
    insert.addBindValue(data.value(QStringLiteral("SEX")));
    insert.addBindValue(data.value(QStringLiteral("DOB")));
    insert.addBindValue(data.value(QStringLiteral("HEIGHT")));
    insert.addBindValue(data.value(QStringLiteral("WEIGHT")));
    insert.addBindValue(data.value(QStringLiteral("MOBILEPHONE")));
    insert.addBindValue(data.value(QStringLiteral("AGE")));

    if (!insert.exec()) {
        QMessageBox::critical(this, tr("添加失败"), insert.lastError().text());
        return;
    }

    DatabaseManager::logEvent(m_userId,
                              QStringLiteral("新增患者：%1").arg(data.value(QStringLiteral("NAME")).toString()));
    refresh();
    emit statusMessage(tr("已添加患者“%1”").arg(data.value(QStringLiteral("NAME")).toString()));
}

void PatientPage::onEdit()
{
    const QString id = currentPatientId();
    if (id.isEmpty()) {
        QMessageBox::information(this, tr("修改"), tr("请先在表格中选择一条患者记录。"));
        return;
    }
    if (m_showingQueryResult) {
        QMessageBox::information(this, tr("修改"),
                                 tr("当前显示的是查询结果，请先点击“显示全部”再修改。"));
        return;
    }

    QSqlQuery select(DatabaseManager::instance().database());
    select.prepare(QStringLiteral("SELECT * FROM Patient WHERE ID = ?"));
    select.addBindValue(id);
    if (!select.exec() || !select.next()) {
        QMessageBox::warning(this, tr("修改"), tr("读取该患者记录失败。"));
        return;
    }

    QVariantMap data;
    const QSqlRecord record = select.record();
    for (int i = 0; i < record.count(); ++i)
        data.insert(record.fieldName(i), select.value(i));

    PatientDialog dialog(this);
    dialog.setEditMode(true);
    dialog.setPatient(data);
    if (dialog.exec() != QDialog::Accepted)
        return;

    const QVariantMap changed = dialog.patient();
    QSqlQuery update(DatabaseManager::instance().database());
    update.prepare(QStringLiteral(
        "UPDATE Patient SET ID_CARD = ?, NAME = ?, SEX = ?, DOB = ?, HEIGHT = ?, "
        "WEIGHT = ?, MOBILEPHONE = ?, AGE = ? WHERE ID = ?"));
    update.addBindValue(changed.value(QStringLiteral("ID_CARD")));
    update.addBindValue(changed.value(QStringLiteral("NAME")));
    update.addBindValue(changed.value(QStringLiteral("SEX")));
    update.addBindValue(changed.value(QStringLiteral("DOB")));
    update.addBindValue(changed.value(QStringLiteral("HEIGHT")));
    update.addBindValue(changed.value(QStringLiteral("WEIGHT")));
    update.addBindValue(changed.value(QStringLiteral("MOBILEPHONE")));
    update.addBindValue(changed.value(QStringLiteral("AGE")));
    update.addBindValue(id);

    if (!update.exec()) {
        QMessageBox::critical(this, tr("修改失败"), update.lastError().text());
        return;
    }

    DatabaseManager::logEvent(m_userId,
                              QStringLiteral("修改患者：%1").arg(changed.value(QStringLiteral("NAME")).toString()));
    refresh();
    emit statusMessage(tr("已保存对“%1”的修改，表格已刷新")
                           .arg(changed.value(QStringLiteral("NAME")).toString()));
}

void PatientPage::onRemove()
{
    const QString id = currentPatientId();
    if (id.isEmpty()) {
        QMessageBox::information(this, tr("删除"), tr("请先在表格中选择一条患者记录。"));
        return;
    }
    if (m_showingQueryResult) {
        QMessageBox::information(this, tr("删除"),
                                 tr("当前显示的是查询结果，请先点击“显示全部”再删除。"));
        return;
    }

    const QString name = m_view->model()->index(m_view->currentIndex().row(), 2).data().toString();
    const auto answer = QMessageBox::question(
        this, tr("删除确认"),
        tr("确定要删除患者“%1”的记录吗？\n删除后不可恢复。").arg(name),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes)
        return;

    QSqlQuery remove(DatabaseManager::instance().database());
    remove.prepare(QStringLiteral("DELETE FROM Patient WHERE ID = ?"));
    remove.addBindValue(id);
    if (!remove.exec()) {
        QMessageBox::critical(this, tr("删除失败"), remove.lastError().text());
        return;
    }

    DatabaseManager::logEvent(m_userId, QStringLiteral("删除患者：%1").arg(name));
    refresh();
    emit statusMessage(tr("已删除患者“%1”").arg(name));
}

void PatientPage::onCurrentRowChanged()
{
    // 选中行变化时，状态栏同步显示当前患者
    const QModelIndex index = m_view->currentIndex();
    if (!index.isValid())
        return;
    const QString name = m_view->model()->index(index.row(), 2).data().toString();
    const QString idCard = m_view->model()->index(index.row(), 1).data().toString();
    if (!name.isEmpty())
        emit statusMessage(tr("当前选中：%1（%2）").arg(name, idCard));
}
