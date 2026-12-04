#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>

class QLineEdit;

/**
 * 登录对话框：校验 User 表中的用户名与密码。
 * 登录成功后可通过 userId() / fullName() 取得当前操作人。
 */
class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);

    QString userId() const { return m_userId; }
    QString fullName() const { return m_fullName; }

private slots:
    void tryLogin();

private:
    QLineEdit *m_userEdit = nullptr;
    QLineEdit *m_pwdEdit = nullptr;
    QString m_userId;
    QString m_fullName;
};

#endif // LOGINDIALOG_H
