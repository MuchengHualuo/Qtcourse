#ifndef PATIENTDIALOG_H
#define PATIENTDIALOG_H

#include <QDialog>
#include <QVariantMap>

class QComboBox;
class QDateEdit;
class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QSpinBox;

/**
 * 患者信息编辑对话框：新增与修改共用。
 * 通过 setPatient() 回填数据，通过 patient() 取回用户填写的内容。
 */
class PatientDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PatientDialog(QWidget *parent = nullptr);

    void setPatient(const QVariantMap &data);
    QVariantMap patient() const;

    void setEditMode(bool edit);   // 修改时标题不同

private slots:
    void onBirthdayChanged();
    void onAccept();

private:
    bool validateInput();

    QLineEdit *m_idCard = nullptr;
    QLineEdit *m_name = nullptr;
    QComboBox *m_sex = nullptr;
    QDateEdit *m_birthday = nullptr;
    QDoubleSpinBox *m_height = nullptr;
    QDoubleSpinBox *m_weight = nullptr;
    QLineEdit *m_phone = nullptr;
    QSpinBox *m_age = nullptr;
    QLabel *m_tip = nullptr;
};

#endif // PATIENTDIALOG_H
