#include "ui/Delegates.h"

#include <QComboBox>
#include <QDateEdit>
#include <QDoubleSpinBox>

// ---------------------------------------------------------------- 性别

QWidget *SexDelegate::createEditor(QWidget *parent,
                                   const QStyleOptionViewItem &,
                                   const QModelIndex &) const
{
    auto *editor = new QComboBox(parent);
    editor->addItems({QStringLiteral("男"), QStringLiteral("女")});
    return editor;
}

void SexDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    auto *combo = qobject_cast<QComboBox *>(editor);
    if (!combo)
        return;
    const QString value = index.data(Qt::EditRole).toString();
    const int pos = combo->findText(value);
    combo->setCurrentIndex(pos < 0 ? 0 : pos);
}

void SexDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
                               const QModelIndex &index) const
{
    auto *combo = qobject_cast<QComboBox *>(editor);
    if (combo)
        model->setData(index, combo->currentText(), Qt::EditRole);
}

// ---------------------------------------------------------------- 日期

QWidget *DateDelegate::createEditor(QWidget *parent,
                                    const QStyleOptionViewItem &,
                                    const QModelIndex &) const
{
    auto *editor = new QDateEdit(parent);
    editor->setCalendarPopup(true);
    editor->setDisplayFormat(QStringLiteral("yyyy-MM-dd"));
    return editor;
}

void DateDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    auto *dateEdit = qobject_cast<QDateEdit *>(editor);
    if (!dateEdit)
        return;
    // 数据库里可能是 date 或 datetime，统一按字符串前 10 位解析
    const QDate date = QDate::fromString(index.data(Qt::EditRole).toString().left(10),
                                         QStringLiteral("yyyy-MM-dd"));
    dateEdit->setDate(date.isValid() ? date : QDate(1990, 1, 1));
}

void DateDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
                                const QModelIndex &index) const
{
    auto *dateEdit = qobject_cast<QDateEdit *>(editor);
    if (dateEdit)
        model->setData(index, dateEdit->date().toString(QStringLiteral("yyyy-MM-dd")),
                       Qt::EditRole);
}

// ---------------------------------------------------------------- 数值

DoubleDelegate::DoubleDelegate(double min, double max, QObject *parent)
    : QStyledItemDelegate(parent), m_min(min), m_max(max)
{
}

QWidget *DoubleDelegate::createEditor(QWidget *parent,
                                      const QStyleOptionViewItem &,
                                      const QModelIndex &) const
{
    auto *editor = new QDoubleSpinBox(parent);
    editor->setRange(m_min, m_max);
    editor->setDecimals(1);
    editor->setSingleStep(0.5);
    return editor;
}

void DoubleDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    auto *spin = qobject_cast<QDoubleSpinBox *>(editor);
    if (spin)
        spin->setValue(index.data(Qt::EditRole).toDouble());
}

void DoubleDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
                                  const QModelIndex &index) const
{
    auto *spin = qobject_cast<QDoubleSpinBox *>(editor);
    if (spin) {
        spin->interpretText();
        model->setData(index, spin->value(), Qt::EditRole);
    }
}
