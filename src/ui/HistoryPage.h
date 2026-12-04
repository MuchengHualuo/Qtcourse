#ifndef HISTORYPAGE_H
#define HISTORYPAGE_H

#include <QWidget>

class QSqlQueryModel;
class QTableView;

/**
 * 操作记录页（选做）：显示 History 表中的登录、新增、修改、删除等事件。
 */
class HistoryPage : public QWidget
{
    Q_OBJECT

public:
    explicit HistoryPage(QWidget *parent = nullptr);

    void refresh();

signals:
    void statusMessage(const QString &message);

private:
    QSqlQueryModel *m_model = nullptr;
    QTableView *m_view = nullptr;
};

#endif // HISTORYPAGE_H
