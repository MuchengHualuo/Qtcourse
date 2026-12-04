#include "db/DatabaseManager.h"
#include "ui/LoginDialog.h"
#include "ui/MainWindow.h"

#include <QApplication>
#include <QFont>
#include <QLibraryInfo>
#include <QLocale>
#include <QMessageBox>
#include <QTranslator>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("医院诊疗信息系统"));
    QApplication::setApplicationVersion(QStringLiteral("1.0"));

    // 标准对话框按钮中文化
    QTranslator qtTranslator;
    QTranslator qtBaseTranslator;
    const QString localDir = QCoreApplication::applicationDirPath() + QStringLiteral("/translations");
    if (!qtTranslator.load(QLocale(QLocale::Chinese, QLocale::China), QStringLiteral("qt"),
                           QStringLiteral("_"), localDir)) {
        qtTranslator.load(QLocale(QLocale::Chinese, QLocale::China), QStringLiteral("qt"),
                          QStringLiteral("_"), QLibraryInfo::path(QLibraryInfo::TranslationsPath));
    }
    if (!qtBaseTranslator.load(QLocale(QLocale::Chinese, QLocale::China), QStringLiteral("qtbase"),
                               QStringLiteral("_"), localDir)) {
        qtBaseTranslator.load(QLocale(QLocale::Chinese, QLocale::China), QStringLiteral("qtbase"),
                              QStringLiteral("_"), QLibraryInfo::path(QLibraryInfo::TranslationsPath));
    }
    app.installTranslator(&qtTranslator);
    app.installTranslator(&qtBaseTranslator);

    app.setFont(QFont(QStringLiteral("Microsoft YaHei"), 10));

    // 连接数据库失败时给出明确提示后退出，避免带着空库继续运行
    DatabaseManager &db = DatabaseManager::instance();
    if (!db.open()) {
        QMessageBox::critical(nullptr, QObject::tr("数据库连接失败"), db.lastError());
        return 1;
    }

    LoginDialog loginDialog;
    if (loginDialog.exec() != QDialog::Accepted)
        return 0;

    MainWindow window(loginDialog.userId(), loginDialog.fullName());
    window.show();

    return app.exec();
}
