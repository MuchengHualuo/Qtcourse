#include "ui/LoginDialog.h"

#include "db/DatabaseManager.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QVBoxLayout>

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("医院诊疗系统 - 登录"));
    setFixedSize(380, 260);

    auto *title = new QLabel(tr("医院诊疗信息系统"), this);
    QFont titleFont = title->font();
    titleFont.setPointSize(16);
    titleFont.setBold(true);
    title->setFont(titleFont);
    title->setAlignment(Qt::AlignCenter);

    auto *subTitle = new QLabel(tr("用户信息管理 · Qt SQL + View/Model"), this);
    subTitle->setAlignment(Qt::AlignCenter);
    subTitle->setStyleSheet(QStringLiteral("color:#6b7280;"));

    m_userEdit = new QLineEdit(this);
    m_userEdit->setPlaceholderText(tr("请输入用户名"));
    m_pwdEdit = new QLineEdit(this);
    m_pwdEdit->setPlaceholderText(tr("请输入密码"));
    m_pwdEdit->setEchoMode(QLineEdit::Password);

    auto *form = new QFormLayout;
    form->setLabelAlignment(Qt::AlignRight);
    form->addRow(tr("用户名："), m_userEdit);
    form->addRow(tr("密　码："), m_pwdEdit);

    auto *loginButton = new QPushButton(tr("登录"), this);
    loginButton->setDefault(true);
    auto *cancelButton = new QPushButton(tr("退出"), this);

    auto *buttonLayout = new QHBoxLayout;
    buttonLayout->addStretch();
    buttonLayout->addWidget(loginButton);
    buttonLayout->addWidget(cancelButton);

    auto *hint = new QLabel(tr("演示账号：chenly / 123456"), this);
    hint->setStyleSheet(QStringLiteral("color:#9ca3af;"));
    hint->setAlignment(Qt::AlignCenter);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(28, 20, 28, 18);
    layout->setSpacing(10);
    layout->addWidget(title);
    layout->addWidget(subTitle);
    layout->addSpacing(6);
    layout->addLayout(form);
    layout->addLayout(buttonLayout);
    layout->addWidget(hint);

    connect(loginButton, &QPushButton::clicked, this, &LoginDialog::tryLogin);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_pwdEdit, &QLineEdit::returnPressed, this, &LoginDialog::tryLogin);
    connect(m_userEdit, &QLineEdit::returnPressed, m_pwdEdit,
            qOverload<>(&QWidget::setFocus));

    m_userEdit->setFocus();
}

void LoginDialog::tryLogin()
{
    const QString userName = m_userEdit->text().trimmed();
    const QString password = m_pwdEdit->text();

    if (userName.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, tr("登录"), tr("用户名和密码不能为空。"));
        return;
    }

    // 使用预编译语句绑定参数，避免 SQL 注入
    QSqlQuery query(DatabaseManager::instance().database());
    query.prepare(QStringLiteral(
        "SELECT ID, FULLNAME FROM `User` WHERE USERNAME = ? AND PASSWORD = ?"));
    query.addBindValue(userName);
    query.addBindValue(password);

    if (!query.exec()) {
        QMessageBox::critical(this, tr("登录失败"),
                              tr("查询用户表出错：\n%1").arg(query.lastError().text()));
        return;
    }

    if (!query.next()) {
        QMessageBox::warning(this, tr("登录失败"),
                             tr("用户名或密码错误，请重新输入。"));
        m_pwdEdit->clear();
        m_pwdEdit->setFocus();
        return;
    }

    m_userId = query.value(0).toString();
    m_fullName = query.value(1).toString();
    DatabaseManager::logEvent(m_userId, QStringLiteral("登录系统"));
    accept();
}
