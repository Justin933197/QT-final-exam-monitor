#include "gamestyle.h"

#include <QApplication>
#include <QDialog>
#include <QFont>
#include <QGuiApplication>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QMainWindow>
#include <QMessageBox>
#include <QProgressBar>
#include <QPushButton>
#include <QScrollArea>
#include <QScreen>
#include <QVBoxLayout>

QString commonGameStyleSheet()
{
    return QStringLiteral(
        "QDialog, QMainWindow { background: #f5f7fb; color: #253043; }"
        "QLabel { color: #303846; }"
        "QGroupBox { background: white; border: 1px solid #d7dee8; border-radius: 7px; "
        "margin-top: 8px; padding-top: 7px; font-weight: 600; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 4px; }"
        "QPushButton { min-height: 28px; padding: 3px 12px; border: 1px solid #9fb3c8; "
        "border-radius: 5px; background: white; color: #24415f; }"
        "QPushButton:hover { background: #eaf2ff; border-color: #4d8df7; }"
        "QPushButton:pressed { background: #dce9ff; }"
        "QPushButton:disabled { color: #9aa5b1; background: #edf1f5; border-color: #d7dee8; }"
        "QProgressBar { min-height: 20px; border: 1px solid #b9c4d0; border-radius: 4px; "
        "text-align: center; background: #edf1f5; color: #253043; }"
        "QProgressBar::chunk { background: #4d8df7; border-radius: 3px; }"
        "QLineEdit, QSpinBox, QDoubleSpinBox, QTableWidget { background: white; "
        "border: 1px solid #c9d3df; border-radius: 4px; padding: 4px; }"
        "QHeaderView::section { background: #eaf2ff; color: #24415f; padding: 6px; "
        "border: none; border-bottom: 1px solid #c9d3df; }"
        "QScrollArea { border: none; background: transparent; }"
        "QScrollArea > QWidget > QWidget { background: transparent; }");
}

void resizeGameWindow(QDialog *dialog, int subjectCount)
{
    if (!dialog)
        return;

    QSize desiredSize;
    if (subjectCount <= 4)
        desiredSize = QSize(1100, 760);
    else if (subjectCount <= 6)
        desiredSize = QSize(1220, 840);
    else
        desiredSize = QSize(1360, 920);

    if (QScreen *screen = QGuiApplication::primaryScreen()) {
        const QRect available = screen->availableGeometry();
        desiredSize.setWidth(qMin(desiredSize.width(), qRound(available.width() * 0.94)));
        desiredSize.setHeight(qMin(desiredSize.height(), qRound(available.height() * 0.90)));
    }

    dialog->setMinimumSize(qMin(900, desiredSize.width()),
                           qMin(650, desiredSize.height()));
    dialog->resize(desiredSize);
}

void showGameFinishedDialog(QWidget *gameWindow,
                            const QString &title,
                            const QString &summary)
{
    if (!gameWindow)
        return;

    QMessageBox box(QMessageBox::Information, title, summary,
                    QMessageBox::NoButton, gameWindow);
    QPushButton *mainMenuButton = box.addButton(QObject::tr("返回主菜单"),
                                                 QMessageBox::AcceptRole);
    QPushButton *stayButton = box.addButton(QObject::tr("留在成绩界面"),
                                             QMessageBox::RejectRole);
    box.setDefaultButton(mainMenuButton);
    box.exec();

    if (box.clickedButton() != mainMenuButton) {
        Q_UNUSED(stayButton);
        return;
    }

    QWidget *mainWindow = nullptr;
    const QWidgetList topLevels = QApplication::topLevelWidgets();
    for (QWidget *widget : topLevels) {
        if (widget->objectName() == QStringLiteral("MainWindow")) {
            mainWindow = widget;
        } else if (widget->objectName() == QStringLiteral("ChooseWindow")) {
            widget->close();
        }
    }

    gameWindow->close();
    if (mainWindow) {
        mainWindow->show();
        mainWindow->raise();
        mainWindow->activateWindow();
    }
}

void applyPresetGameLayout(QDialog *dialog,
                           const QString &title,
                           int subjectCount,
                           const QString &modeDescription)
{
    if (!dialog || dialog->property("unifiedGameLayoutApplied").toBool())
        return;
    dialog->setProperty("unifiedGameLayoutApplied", true);

    const QList<QWidget *> legacyTopLevelWidgets =
        dialog->findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly);
    for (QWidget *widget : legacyTopLevelWidgets)
        widget->hide();

    resizeGameWindow(dialog, subjectCount);
    dialog->setStyleSheet(commonGameStyleSheet());

    auto *root = new QVBoxLayout(dialog);
    root->setContentsMargins(14, 12, 14, 12);
    root->setSpacing(8);

    auto *header = new QHBoxLayout;
    auto *titleLabel = new QLabel(title, dialog);
    titleLabel->setObjectName("unifiedGameTitle");
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(17);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    header->addWidget(titleLabel);
    header->addStretch();

    auto *timeLabel = dialog->findChild<QLabel *>("Time");
    if (!timeLabel)
        timeLabel = new QLabel(dialog);
    timeLabel->setObjectName("unifiedGameTimeLabel");
    timeLabel->setMinimumWidth(150);
    timeLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    header->addWidget(timeLabel);
    timeLabel->show();
    root->addLayout(header);

    auto *timelineGroup = new QGroupBox(QObject::tr("时间线"), dialog);
    timelineGroup->setObjectName("unifiedTimelineGroup");
    auto *timelineLayout = new QVBoxLayout(timelineGroup);
    auto *timeline = dialog->findChild<QProgressBar *>("TimeLine");
    if (!timeline)
        timeline = new QProgressBar(timelineGroup);
    timeline->setObjectName("TimeLine");
    timeline->setTextVisible(true);
    timeline->setFormat(QObject::tr("剩余时间 %p%"));
    timeline->setMinimumHeight(25);
    timelineLayout->addWidget(timeline);
    timeline->show();
    root->addWidget(timelineGroup);

    auto *values = new QHBoxLayout;
    auto *moodLabel = new QLabel(QObject::tr("心情值"), dialog);
    auto *moodBar = dialog->findChild<QProgressBar *>("mood_value");
    if (!moodBar)
        moodBar = new QProgressBar(dialog);
    moodBar->setFormat("%p%");
    auto *luckLabel = new QLabel(QObject::tr("运气值"), dialog);
    auto *luckBar = dialog->findChild<QProgressBar *>("lucky_value");
    if (!luckBar)
        luckBar = new QProgressBar(dialog);
    luckBar->setFormat("%p%");
    values->addWidget(moodLabel);
    values->addWidget(moodBar, 1);
    values->addSpacing(20);
    values->addWidget(luckLabel);
    values->addWidget(luckBar, 1);
    root->addLayout(values);
    moodBar->show();
    luckBar->show();

    auto *statusLabel = new QLabel(
        QObject::tr("点击“复习”提升对应科目的掌握度；未复习的科目会持续遗忘。"), dialog);
    statusLabel->setObjectName("unifiedStatusLabel");
    statusLabel->setWordWrap(true);
    root->addWidget(statusLabel);

    auto *scroll = new QScrollArea(dialog);
    scroll->setObjectName("unifiedSubjectScrollArea");
    scroll->setWidgetResizable(true);
    auto *subjectContainer = new QWidget(scroll);
    auto *subjectLayout = new QVBoxLayout(subjectContainer);
    subjectLayout->setContentsMargins(4, 4, 4, 4);
    subjectLayout->setSpacing(7);

    for (int i = 1; i <= subjectCount; ++i) {
        auto *reviewButton = dialog->findChild<QPushButton *>(QStringLiteral("review%1").arg(i));
        auto *progress = dialog->findChild<QProgressBar *>(QStringLiteral("subject%1").arg(i));
        if (!reviewButton || !progress)
            continue;

        auto *row = new QGroupBox(QObject::tr("科目%1").arg(i), subjectContainer);
        row->setObjectName(QStringLiteral("unifiedSubjectCard%1").arg(i));
        auto *rowLayout = new QHBoxLayout(row);
        progress->setStyleSheet(QString());
        progress->setFont(dialog->font());
        progress->setFormat("%p%");
        progress->setMinimumHeight(22);
        reviewButton->setStyleSheet(QString());
        reviewButton->setFont(dialog->font());
        reviewButton->setMinimumWidth(92);
        rowLayout->addWidget(progress, 1);
        rowLayout->addWidget(reviewButton);
        progress->show();
        reviewButton->show();
        subjectLayout->addWidget(row);
    }
    subjectLayout->addStretch();
    scroll->setWidget(subjectContainer);
    root->addWidget(scroll, 1);

    auto *activityRow = new QHBoxLayout;
    auto *eventBox = new QGroupBox(QObject::tr("事件栏"), dialog);
    eventBox->setObjectName("presetEventBox");
    auto *eventLayout = new QVBoxLayout(eventBox);
    auto *eventHint = new QLabel(QObject::tr("复习过程中会随机出现突发事件。"), eventBox);
    eventHint->setObjectName("presetEventHint");
    eventHint->setWordWrap(true);
    eventLayout->addWidget(eventHint);

    auto *itemBox = new QGroupBox(QObject::tr("物品栏（限时点击）"), dialog);
    itemBox->setObjectName("presetItemBox");
    auto *itemLayout = new QHBoxLayout(itemBox);
    auto *itemHint = new QLabel(QObject::tr("等待物品刷新……"), itemBox);
    itemHint->setObjectName("presetItemHint");
    auto *itemButton = new QPushButton(itemBox);
    itemButton->setObjectName("presetItemButton");
    itemButton->setVisible(false);
    itemLayout->addWidget(itemHint, 1);
    itemLayout->addWidget(itemButton);
    activityRow->addWidget(eventBox, 1);
    activityRow->addWidget(itemBox, 1);
    root->addLayout(activityRow);

    auto *descriptionBox = new QGroupBox(QObject::tr("模式说明"), dialog);
    descriptionBox->setObjectName("unifiedModeDescription");
    auto *descriptionLayout = new QVBoxLayout(descriptionBox);
    auto *descriptionLabel = new QLabel(modeDescription, descriptionBox);
    descriptionLabel->setWordWrap(true);
    descriptionLayout->addWidget(descriptionLabel);
    root->addWidget(descriptionBox);
}

void applySelectionWindowStyle(QMainWindow *window,
                               const QString &title,
                               const QString &subtitle,
                               const QList<QPushButton *> &buttons)
{
    if (!window || window->property("unifiedSelectionStyleApplied").toBool())
        return;
    window->setProperty("unifiedSelectionStyleApplied", true);
    window->resize(800, 600);
    window->setMinimumSize(680, 500);
    window->setStyleSheet(commonGameStyleSheet());

    QWidget *oldCentral = window->takeCentralWidget();
    auto *central = new QWidget(window);
    auto *root = new QVBoxLayout(central);
    root->setContentsMargins(90, 60, 90, 60);
    root->setSpacing(14);
    root->addStretch();

    auto *titleLabel = new QLabel(title, central);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(24);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter);
    root->addWidget(titleLabel);

    auto *subtitleLabel = new QLabel(subtitle, central);
    subtitleLabel->setWordWrap(true);
    subtitleLabel->setAlignment(Qt::AlignCenter);
    root->addWidget(subtitleLabel);
    root->addSpacing(12);

    auto *card = new QGroupBox(central);
    auto *buttonLayout = new QVBoxLayout(card);
    buttonLayout->setContentsMargins(28, 25, 28, 25);
    buttonLayout->setSpacing(14);
    for (QPushButton *button : buttons) {
        if (!button)
            continue;
        button->setStyleSheet(QString());
        button->setFont(window->font());
        button->setMinimumHeight(56);
        buttonLayout->addWidget(button);
        button->show();
    }
    root->addWidget(card);
    root->addStretch();
    window->setCentralWidget(central);
    if (oldCentral)
        oldCentral->deleteLater();
}
