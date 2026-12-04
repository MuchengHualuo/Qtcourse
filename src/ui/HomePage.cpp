#include "ui/HomePage.h"

#include <QColor>
#include <QGridLayout>
#include <QLabel>
#include <QToolButton>
#include <QVBoxLayout>

namespace {

QToolButton *createEntry(QWidget *parent, const QString &text, const QString &subText,
                         const QString &color)
{
    auto *button = new QToolButton(parent);
    button->setText(text);
    button->setToolTip(subText);
    button->setToolButtonStyle(Qt::ToolButtonTextOnly);
    button->setMinimumSize(180, 120);
    button->setCursor(Qt::PointingHandCursor);
    button->setStyleSheet(QStringLiteral(
                              "QToolButton { background:%1; color:white; border:none;"
                              " border-radius:10px; font-size:16px; font-weight:bold; }"
                              "QToolButton:hover { background:%2; }")
                              .arg(color, QColor(color).darker(110).name()));
    return button;
}

} // namespace

HomePage::HomePage(QWidget *parent)
    : QWidget(parent)
{
    auto *title = new QLabel(tr("医院诊疗信息系统"), this);
    QFont titleFont = title->font();
    titleFont.setPointSize(22);
    titleFont.setBold(true);
    title->setFont(titleFont);
    title->setAlignment(Qt::AlignCenter);

    auto *subtitle = new QLabel(tr("请选择要进入的功能模块"), this);
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet(QStringLiteral("color:#6b7280; font-size:12pt;"));

    auto *patientButton = createEntry(this, tr("患者管理"), tr("患者信息查询与维护"),
                                      QStringLiteral("#2f7ed8"));
    auto *doctorButton = createEntry(this, tr("医生管理"), tr("按科室查看医生"),
                                     QStringLiteral("#3aa76d"));
    auto *historyButton = createEntry(this, tr("操作记录"), tr("查看系统操作日志"),
                                      QStringLiteral("#8a6fd1"));

    auto *grid = new QGridLayout;
    grid->setSpacing(24);
    grid->addWidget(patientButton, 0, 0);
    grid->addWidget(doctorButton, 0, 1);
    grid->addWidget(historyButton, 0, 2);

    auto *card = new QLabel(this);
    card->setText(tr("2024414290302　陈良宇"));
    card->setAlignment(Qt::AlignCenter);
    card->setStyleSheet(QStringLiteral("color:#9ca3af; font-size:11pt;"));

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 40, 40, 30);
    layout->addStretch();
    layout->addWidget(title);
    layout->addWidget(subtitle);
    layout->addSpacing(30);
    layout->addLayout(grid, Qt::AlignCenter);
    layout->addSpacing(30);
    layout->addWidget(card);
    layout->addStretch();

    connect(patientButton, &QToolButton::clicked, this, &HomePage::patientRequested);
    connect(doctorButton, &QToolButton::clicked, this, &HomePage::doctorRequested);
    connect(historyButton, &QToolButton::clicked, this, &HomePage::historyRequested);
}
