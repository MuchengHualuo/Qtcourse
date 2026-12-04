#include "ui/MainWindow.h"

#include "db/DatabaseManager.h"
#include "ui/DoctorPage.h"
#include "ui/HistoryPage.h"
#include "ui/HomePage.h"
#include "ui/PatientPage.h"

#include <QAction>
#include <QApplication>
#include <QLabel>
#include <QMessageBox>
#include <QStackedWidget>
#include <QStatusBar>
#include <QStyle>
#include <QToolBar>

MainWindow::MainWindow(const QString &userId, const QString &fullName, QWidget *parent)
    : QMainWindow(parent), m_userId(userId), m_fullName(fullName)
{
    setWindowTitle(tr("医院诊疗信息系统 - Qt SQL 实验三"));
    resize(1000, 640);

    m_homePage = new HomePage(this);
    m_patientPage = new PatientPage(m_userId, this);
    m_doctorPage = new DoctorPage(this);
    m_historyPage = new HistoryPage(this);

    m_stack = new QStackedWidget(this);
    m_stack->addWidget(m_homePage);      // 0
    m_stack->addWidget(m_patientPage);   // 1
    m_stack->addWidget(m_doctorPage);    // 2
    m_stack->addWidget(m_historyPage);   // 3
    setCentralWidget(m_stack);

    createToolBar();
    createStatusBar();

    // 首页三个入口按钮 -> 切换页面
    connect(m_homePage, &HomePage::patientRequested, this, &MainWindow::showPatient);
    connect(m_homePage, &HomePage::doctorRequested, this, &MainWindow::showDoctor);
    connect(m_homePage, &HomePage::historyRequested, this, &MainWindow::showHistory);

    // 各页面的状态提示统一显示到状态栏
    connect(m_patientPage, &PatientPage::statusMessage, this, [this](const QString &msg) {
        statusBar()->showMessage(msg, 5000);
    });
    connect(m_doctorPage, &DoctorPage::statusMessage, this, [this](const QString &msg) {
        statusBar()->showMessage(msg, 5000);
    });
    connect(m_historyPage, &HistoryPage::statusMessage, this, [this](const QString &msg) {
        statusBar()->showMessage(msg, 5000);
    });

    showHome();
}

void MainWindow::createToolBar()
{
    auto *toolBar = addToolBar(tr("主工具栏"));
    toolBar->setMovable(false);
    toolBar->setIconSize(QSize(20, 20));
    toolBar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);

    // 工具栏用代码创建，图标取系统标准图标
    m_homeAction = toolBar->addAction(style()->standardIcon(QStyle::SP_DirHomeIcon),
                                      tr("返回首页"));
    m_refreshAction = toolBar->addAction(style()->standardIcon(QStyle::SP_BrowserReload),
                                         tr("刷新"));
    toolBar->addSeparator();
    auto *aboutAction = toolBar->addAction(style()->standardIcon(QStyle::SP_MessageBoxInformation),
                                           tr("关于"));

    connect(m_homeAction, &QAction::triggered, this, &MainWindow::showHome);
    connect(m_refreshAction, &QAction::triggered, this, &MainWindow::refreshCurrent);
    connect(aboutAction, &QAction::triggered, this, &MainWindow::showAbout);
}

void MainWindow::createStatusBar()
{
    statusBar()->showMessage(tr("数据库已连接，欢迎使用"));

    // 右侧固定显示：当前操作人 + 学号姓名 + 数据库连接
    m_userLabel = new QLabel(this);
    m_userLabel->setText(tr("当前用户：%1　|　2024414290302　陈良宇").arg(m_fullName));
    m_userLabel->setStyleSheet(QStringLiteral("color:#374151; padding-right:8px;"));

    m_connLabel = new QLabel(this);
    m_connLabel->setText(DatabaseManager::instance().connectionInfo());
    m_connLabel->setStyleSheet(QStringLiteral("color:#6b7280;"));

    statusBar()->addPermanentWidget(m_connLabel);
    statusBar()->addPermanentWidget(m_userLabel);
}

void MainWindow::showHome()
{
    m_stack->setCurrentWidget(m_homePage);
    updateToolBarState();
    statusBar()->showMessage(tr("已返回首页"), 3000);
}

void MainWindow::showPatient()
{
    m_patientPage->refresh();
    m_stack->setCurrentWidget(m_patientPage);
    updateToolBarState();
    statusBar()->showMessage(tr("患者信息管理"), 3000);
}

void MainWindow::showDoctor()
{
    m_doctorPage->refresh();
    m_stack->setCurrentWidget(m_doctorPage);
    updateToolBarState();
    statusBar()->showMessage(tr("医生信息管理"), 3000);
}

void MainWindow::showHistory()
{
    m_historyPage->refresh();
    m_stack->setCurrentWidget(m_historyPage);
    updateToolBarState();
    statusBar()->showMessage(tr("操作记录"), 3000);
}

void MainWindow::refreshCurrent()
{
    if (m_stack->currentWidget() == m_patientPage)
        m_patientPage->refresh();
    else if (m_stack->currentWidget() == m_doctorPage)
        m_doctorPage->refresh();
    else if (m_stack->currentWidget() == m_historyPage)
        m_historyPage->refresh();
    statusBar()->showMessage(tr("已刷新当前页面"), 3000);
}

void MainWindow::updateToolBarState()
{
    const bool atHome = (m_stack->currentWidget() == m_homePage);
    m_homeAction->setEnabled(!atHome);
    m_refreshAction->setEnabled(!atHome);
}

void MainWindow::showAbout()
{
    QMessageBox::about(
        this, tr("关于"),
        tr("<h3>医院诊疗信息系统</h3>"
           "<p>Qt 应用程序开发 · 实验三</p>"
           "<p>开发者：陈良宇<br/>学号：2024414290302<br/>"
           "班级：软件三班</p>"
           "<p>技术要点：QSqlDatabase / QSqlTableModel / QSqlQueryModel / "
           "QTableView / 自定义代理 / QStackedWidget</p>"));
}
