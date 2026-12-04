#include "ui/PatientDialog.h"

#include <QComboBox>
#include <QDateEdit>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QSpinBox>
#include <QVBoxLayout>

PatientDialog::PatientDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("新增患者"));
    setMinimumWidth(420);

    m_idCard = new QLineEdit(this);
    m_idCard->setPlaceholderText(tr("18 位身份证号"));
    m_idCard->setMaxLength(18);
    m_name = new QLineEdit(this);
    m_name->setPlaceholderText(tr("请输入姓名"));
    m_sex = new QComboBox(this);
    m_sex->addItems({QStringLiteral("男"), QStringLiteral("女")});
    m_birthday = new QDateEdit(QDate(1990, 1, 1), this);
    m_birthday->setCalendarPopup(true);
    m_birthday->setDisplayFormat(QStringLiteral("yyyy-MM-dd"));
    m_height = new QDoubleSpinBox(this);
    m_height->setRange(50, 250);
    m_height->setDecimals(1);
    m_height->setSuffix(QStringLiteral(" cm"));
    m_height->setValue(170);
    m_weight = new QDoubleSpinBox(this);
    m_weight->setRange(10, 300);
    m_weight->setDecimals(1);
    m_weight->setSuffix(QStringLiteral(" kg"));
    m_weight->setValue(60);
    m_phone = new QLineEdit(this);
    m_phone->setPlaceholderText(tr("11 位手机号"));
    m_phone->setMaxLength(11);
    m_age = new QSpinBox(this);
    m_age->setRange(0, 150);
    m_age->setSuffix(tr(" 岁"));
    m_age->setValue(30);

    auto *form = new QFormLayout;
    form->setLabelAlignment(Qt::AlignRight);
    form->addRow(tr("身份证号 *："), m_idCard);
    form->addRow(tr("姓　　名 *："), m_name);
    form->addRow(tr("性　　别："), m_sex);
    form->addRow(tr("出生日期："), m_birthday);
    form->addRow(tr("身　　高："), m_height);
    form->addRow(tr("体　　重："), m_weight);
    form->addRow(tr("手机号码："), m_phone);
    form->addRow(tr("年　　龄："), m_age);

    m_tip = new QLabel(tr("带 * 的为必填项；年龄可随出生日期自动计算。"), this);
    m_tip->setStyleSheet(QStringLiteral("color:#6b7280;"));

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, this);
    buttons->button(QDialogButtonBox::Save)->setText(tr("保存"));
    buttons->button(QDialogButtonBox::Cancel)->setText(tr("取消"));

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(18, 16, 18, 14);
    layout->addLayout(form);
    layout->addWidget(m_tip);
    layout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, this, &PatientDialog::onAccept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(m_birthday, &QDateEdit::dateChanged, this, &PatientDialog::onBirthdayChanged);
}

void PatientDialog::setPatient(const QVariantMap &data)
{
    m_idCard->setText(data.value(QStringLiteral("ID_CARD")).toString());
    m_name->setText(data.value(QStringLiteral("NAME")).toString());

    const QString sex = data.value(QStringLiteral("SEX")).toString();
    m_sex->setCurrentIndex(sex == QStringLiteral("女") ? 1 : 0);

    const QDate dob = QDate::fromString(
        data.value(QStringLiteral("DOB")).toString().left(10), QStringLiteral("yyyy-MM-dd"));
    if (dob.isValid())
        m_birthday->setDate(dob);

    if (data.contains(QStringLiteral("HEIGHT")))
        m_height->setValue(data.value(QStringLiteral("HEIGHT")).toDouble());
    if (data.contains(QStringLiteral("WEIGHT")))
        m_weight->setValue(data.value(QStringLiteral("WEIGHT")).toDouble());

    m_phone->setText(data.value(QStringLiteral("MOBILEPHONE")).toString());
    if (data.contains(QStringLiteral("AGE")))
        m_age->setValue(data.value(QStringLiteral("AGE")).toInt());
    else
        onBirthdayChanged();
}

QVariantMap PatientDialog::patient() const
{
    QVariantMap data;
    data.insert(QStringLiteral("ID_CARD"), m_idCard->text().trimmed());
    data.insert(QStringLiteral("NAME"), m_name->text().trimmed());
    data.insert(QStringLiteral("SEX"), m_sex->currentText());
    data.insert(QStringLiteral("DOB"), m_birthday->date().toString(QStringLiteral("yyyy-MM-dd")));
    data.insert(QStringLiteral("HEIGHT"), m_height->value());
    data.insert(QStringLiteral("WEIGHT"), m_weight->value());
    data.insert(QStringLiteral("MOBILEPHONE"), m_phone->text().trimmed());
    data.insert(QStringLiteral("AGE"), m_age->value());
    return data;
}

void PatientDialog::setEditMode(bool edit)
{
    setWindowTitle(edit ? tr("修改患者信息") : tr("新增患者"));
}

void PatientDialog::onBirthdayChanged()
{
    const QDate dob = m_birthday->date();
    if (!dob.isValid())
        return;
    const QDate today = QDate::currentDate();
    int age = today.year() - dob.year();
    if (today < dob.addYears(age))
        --age;
    m_age->setValue(qMax(0, age));
}

bool PatientDialog::validateInput()
{
    if (m_name->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, tr("校验"), tr("姓名不能为空。"));
        m_name->setFocus();
        return false;
    }

    const QString idCard = m_idCard->text().trimmed();
    QRegularExpression re(QStringLiteral("^\\d{17}[0-9Xx]$"));
    if (!re.match(idCard).hasMatch()) {
        QMessageBox::warning(this, tr("校验"),
                             tr("身份证号必须是 18 位（末位可为 X）。"));
        m_idCard->setFocus();
        return false;
    }

    const QString phone = m_phone->text().trimmed();
    if (!phone.isEmpty() && !QRegularExpression(QStringLiteral("^1\\d{10}$")).match(phone).hasMatch()) {
        QMessageBox::warning(this, tr("校验"), tr("手机号必须是 11 位数字。"));
        m_phone->setFocus();
        return false;
    }
    return true;
}

void PatientDialog::onAccept()
{
    if (validateInput())
        accept();
}
