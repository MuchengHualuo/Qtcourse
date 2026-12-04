#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>

/**
 * 数据库管理类（单例）。
 * 负责读取 db.ini、建立 ODBC 连接、对外提供 QSqlDatabase，
 * 失败时保存错误信息供界面提示；同时提供操作记录写入功能。
 */
class DatabaseManager
{
public:
    static DatabaseManager &instance();

    bool open(const QString &configFile = QString());
    bool isOpen() const { return m_opened; }
    QString lastError() const { return m_lastError; }
    QString connectionInfo() const { return m_connectionInfo; }

    QSqlDatabase database() const { return m_db; }

    // 写入一条操作记录（对应 History 表）
    static void logEvent(const QString &userId, const QString &event);

private:
    DatabaseManager() = default;
    Q_DISABLE_COPY(DatabaseManager)

    QSqlDatabase m_db;
    QString m_lastError;
    QString m_connectionInfo;
    bool m_opened = false;
};

#endif // DATABASEMANAGER_H
