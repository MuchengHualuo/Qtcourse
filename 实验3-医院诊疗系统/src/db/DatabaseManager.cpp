#include "db/DatabaseManager.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QSettings>
#include <QSqlError>
#include <QSqlQuery>
#include <QUuid>
#include <QVariant>

DatabaseManager &DatabaseManager::instance()
{
    static DatabaseManager manager;
    return manager;
}

bool DatabaseManager::open(const QString &configFile)
{
    if (m_opened)
        return true;

    // 1. 读取配置文件（默认取可执行文件同目录的 db.ini）
    const QString path = configFile.isEmpty()
                             ? QCoreApplication::applicationDirPath() + QStringLiteral("/db.ini")
                             : configFile;
    if (!QFileInfo::exists(path)) {
        m_lastError = QStringLiteral("找不到数据库配置文件：\n%1").arg(path);
        return false;
    }

    const QString appDir = QCoreApplication::applicationDirPath();
    QSettings settings(path, QSettings::IniFormat);
    const QString type = settings.value(QStringLiteral("db/type"), QStringLiteral("sqlite"))
                             .toString().toLower();

    if (QSqlDatabase::contains(QStringLiteral("hospital_conn")))
        QSqlDatabase::removeDatabase(QStringLiteral("hospital_conn"));

    if (type == QStringLiteral("sqlite")) {
        // ---------- SQLite：单文件数据库，随程序发布，免安装 ----------
        const QString file = settings.value(QStringLiteral("sqlite/file"),
                                            QStringLiteral("data/hospital.db")).toString();
        const QString dbFile = QFileInfo(file).isAbsolute() ? file : appDir + QLatin1Char('/') + file;

        if (!QFileInfo::exists(dbFile)) {
            m_lastError = QStringLiteral("找不到数据库文件：\n%1\n请先执行 db/init_sqlite.sql 或复制 data/hospital.db。")
                              .arg(dbFile);
            return false;
        }

        m_db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("hospital_conn"));
        m_db.setDatabaseName(dbFile);
        m_connectionInfo = QStringLiteral("SQLite：%1").arg(QFileInfo(dbFile).fileName());
    } else {
        // ---------- MySQL：通过 ODBC 驱动连接 ----------
        const QString host     = settings.value(QStringLiteral("mysql/host"), QStringLiteral("127.0.0.1")).toString();
        const QString port     = settings.value(QStringLiteral("mysql/port"), QStringLiteral("3306")).toString();
        const QString database = settings.value(QStringLiteral("mysql/database"), QStringLiteral("hospital")).toString();
        const QString user     = settings.value(QStringLiteral("mysql/user"), QStringLiteral("hospital")).toString();
        const QString password = settings.value(QStringLiteral("mysql/password")).toString();
        const QString driver   = settings.value(QStringLiteral("mysql/driver"),
                                                QStringLiteral("MySQL ODBC 26.10 Unicode Driver")).toString();

        // Qt 官方安装包不带 QMYSQL 插件，因此统一走 QODBC
        const QString connStr = QStringLiteral(
                                    "DRIVER={%1};SERVER=%2;PORT=%3;DATABASE=%4;USER=%5;PASSWORD=%6;"
                                    "CHARSET=utf8mb4;")
                                    .arg(driver, host, port, database, user, password);

        m_db = QSqlDatabase::addDatabase(QStringLiteral("QODBC"), QStringLiteral("hospital_conn"));
        m_db.setDatabaseName(connStr);
        m_connectionInfo = QStringLiteral("MySQL：%1@%2:%3").arg(database, host, port);
    }

    if (!m_db.open()) {
        // 2. 连接失败时把驱动返回的原始错误带出来，界面上直接提示
        m_lastError = QStringLiteral("%1\n\n错误：%2")
                          .arg(m_connectionInfo, m_db.lastError().text());
        return false;
    }

    m_opened = true;

    // 3. 统一编码，避免中文乱码
    QSqlQuery query(m_db);
    if (type == QStringLiteral("sqlite"))
        query.exec(QStringLiteral("PRAGMA encoding = 'UTF-8'"));
    else
        query.exec(QStringLiteral("SET NAMES utf8mb4"));
    return true;
}

void DatabaseManager::logEvent(const QString &userId, const QString &event)
{
    DatabaseManager &mgr = instance();
    if (!mgr.isOpen())
        return;

    QSqlQuery query(mgr.m_db);
    query.prepare(QStringLiteral(
        "INSERT INTO History (ID, USER_ID, EVENT) VALUES (?, ?, ?)"));
    query.addBindValue(QUuid::createUuid().toString(QUuid::WithoutBraces).remove('-'));
    query.addBindValue(userId);
    query.addBindValue(event);
    query.exec();
}
