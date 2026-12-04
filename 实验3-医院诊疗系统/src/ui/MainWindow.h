#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QLabel;
class QStackedWidget;
class HomePage;
class PatientPage;
class DoctorPage;
class HistoryPage;

/**
 * 主窗口：用 QStackedWidget 管理首页 / 患者 / 医生 / 操作记录四个页面，
 * 工具栏在代码中创建，状态栏显示当前操作人、学号姓名与数据库连接。
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(const QString &userId, const QString &fullName,
                        QWidget *parent = nullptr);

private slots:
    void showHome();
    void showPatient();
    void showDoctor();
    void showHistory();
    void refreshCurrent();
    void showAbout();

private:
    void createToolBar();
    void createStatusBar();
    void updateToolBarState();

    QString m_userId;
    QString m_fullName;

    QStackedWidget *m_stack = nullptr;
    HomePage *m_homePage = nullptr;
    PatientPage *m_patientPage = nullptr;
    DoctorPage *m_doctorPage = nullptr;
    HistoryPage *m_historyPage = nullptr;

    QAction *m_homeAction = nullptr;
    QAction *m_refreshAction = nullptr;
    QLabel *m_userLabel = nullptr;
    QLabel *m_connLabel = nullptr;
};

#endif // MAINWINDOW_H
