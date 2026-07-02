#include "customgame.h"
#include "gamestyle.h"

#include <QCloseEvent>
#include <QFontMetrics>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPainter>
#include <QProgressBar>
#include <QPushButton>
#include <QRandomGenerator>
#include <QScrollArea>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace {
double bounded(double value, double minimum, double maximum)
{
    return std::max(minimum, std::min(value, maximum));
}
}

class TimelineWidget : public QWidget
{
public:
    TimelineWidget(const QVector<SubjectConfig> &configs, QWidget *parent = nullptr)
        : QWidget(parent), m_configs(configs)
    {
        setMinimumHeight(configs.size() > 6 ? 112 : 88);
        setObjectName("customTimeline");
    }

    void setElapsed(double elapsed)
    {
        m_elapsed = elapsed;
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        if (m_configs.isEmpty())
            return;

        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        const int left = 22;
        const int right = width() - 22;
        const int lineY = 34;
        const double total = m_configs.last().examTimeSeconds;

        painter.setPen(QPen(QColor("#b8c2cc"), 5, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(left, lineY, right, lineY);

        const double ratio = bounded(m_elapsed / total, 0.0, 1.0);
        const int cursorX = left + qRound((right - left) * ratio);
        painter.setPen(QPen(QColor("#3478f6"), 5, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(left, lineY, cursorX, lineY);

        QFont smallFont = painter.font();
        smallFont.setPointSize(8);
        painter.setFont(smallFont);
        for (int i = 0; i < m_configs.size(); ++i) {
            const SubjectConfig &config = m_configs[i];
            const int x = left + qRound((right - left) * config.examTimeSeconds / total);
            const bool passed = m_elapsed >= config.examTimeSeconds;
            painter.setPen(Qt::NoPen);
            painter.setBrush(passed ? QColor("#30a46c") : QColor("#f59e0b"));
            painter.drawEllipse(QPoint(x, lineY), 7, 7);

            const int labelWidth = m_configs.size() > 6 ? 78 : 104;
            const QString shortName = painter.fontMetrics().elidedText(
                config.name, Qt::ElideRight, labelWidth - 4);
            const QString label = QStringLiteral("%1\n%2s").arg(shortName).arg(config.examTimeSeconds);
            const int labelY = lineY + 11 + ((m_configs.size() > 6 && i % 2) ? 25 : 0);
            QRect textRect(x - labelWidth / 2, labelY, labelWidth, 40);
            painter.setPen(QColor("#303846"));
            painter.drawText(textRect, Qt::AlignHCenter | Qt::AlignTop, label);
        }
    }

private:
    QVector<SubjectConfig> m_configs;
    double m_elapsed = 0.0;
};

CustomGame::CustomGame(const QVector<SubjectConfig> &configs, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("期末周模拟 - 自定义模式"));
    resizeGameWindow(this, configs.size());

    for (const SubjectConfig &config : configs) {
        SubjectState state;
        state.config = config;
        state.mastery = bounded(82.0 - config.difficulty * 6.0, 20.0, 76.0);
        m_subjects.append(state);
    }
    if (!m_subjects.isEmpty())
        m_totalSeconds = m_subjects.last().config.examTimeSeconds;

    buildInterface();
    refreshInterface();

    m_timer = new QTimer(this);
    m_timer->setInterval(100);
    connect(m_timer, &QTimer::timeout, this, &CustomGame::updateGame);
    m_timer->start();
}

CustomGame::~CustomGame() = default;

void CustomGame::buildInterface()
{
    auto *root = new QVBoxLayout(this);

    auto *header = new QHBoxLayout;
    auto *title = new QLabel(tr("自定义期末周"), this);
    QFont titleFont = title->font();
    titleFont.setPointSize(17);
    titleFont.setBold(true);
    title->setFont(titleFont);
    header->addWidget(title);
    header->addStretch();
    m_timeLabel = new QLabel(this);
    m_timeLabel->setObjectName("customGameTimeLabel");
    header->addWidget(m_timeLabel);
    root->addLayout(header);

    QVector<SubjectConfig> configs;
    for (const SubjectState &subject : m_subjects)
        configs.append(subject.config);
    m_timeline = new TimelineWidget(configs, this);
    root->addWidget(m_timeline);

    auto *values = new QHBoxLayout;
    auto *moodLabel = new QLabel(tr("心情值"), this);
    m_moodBar = new QProgressBar(this);
    m_moodBar->setObjectName("customMoodBar");
    m_moodBar->setRange(0, 100);
    auto *luckLabel = new QLabel(tr("运气值"), this);
    m_luckBar = new QProgressBar(this);
    m_luckBar->setObjectName("customLuckBar");
    m_luckBar->setRange(0, 100);
    values->addWidget(moodLabel);
    values->addWidget(m_moodBar, 1);
    values->addSpacing(20);
    values->addWidget(luckLabel);
    values->addWidget(m_luckBar, 1);
    root->addLayout(values);

    m_statusLabel = new QLabel(tr("点击“复习”提升掌握度；没有复习的科目会持续遗忘。"), this);
    m_statusLabel->setObjectName("customStatusLabel");
    m_statusLabel->setWordWrap(true);
    root->addWidget(m_statusLabel);

    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    auto *subjectContainer = new QWidget(scroll);
    auto *subjectLayout = new QVBoxLayout(subjectContainer);
    subjectLayout->setContentsMargins(4, 4, 4, 4);

    for (int i = 0; i < m_subjects.size(); ++i) {
        SubjectState &subject = m_subjects[i];
        auto *row = new QGroupBox(
            tr("%1  |  难度 %2  |  %3 秒考试")
                .arg(subject.config.name)
                .arg(subject.config.difficulty, 0, 'f', 1)
                .arg(subject.config.examTimeSeconds),
            subjectContainer);
        auto *rowLayout = new QHBoxLayout(row);
        subject.progress = new QProgressBar(row);
        subject.progress->setObjectName(QStringLiteral("customSubjectProgress%1").arg(i + 1));
        subject.progress->setRange(0, 100);
        subject.reviewButton = new QPushButton(tr("复习"), row);
        subject.reviewButton->setObjectName(QStringLiteral("customReviewButton%1").arg(i + 1));
        subject.reviewButton->setMinimumWidth(92);
        subject.resultLabel = new QLabel(tr("待考试"), row);
        subject.resultLabel->setMinimumWidth(90);
        rowLayout->addWidget(subject.progress, 1);
        rowLayout->addWidget(subject.reviewButton);
        rowLayout->addWidget(subject.resultLabel);
        subjectLayout->addWidget(row);

        connect(subject.reviewButton, &QPushButton::clicked, this,
                [this, i] { reviewSubject(i); });
    }
    subjectLayout->addStretch();
    scroll->setWidget(subjectContainer);
    root->addWidget(scroll, 1);

    auto *itemBox = new QGroupBox(tr("随机物品栏（物品会很快消失）"), this);
    auto *itemLayout = new QHBoxLayout(itemBox);
    m_itemHint = new QLabel(tr("等待物品刷新……"), itemBox);
    m_itemButton = new QPushButton(itemBox);
    m_itemButton->setObjectName("customItemButton");
    m_itemButton->setVisible(false);
    itemLayout->addWidget(m_itemHint, 1);
    itemLayout->addWidget(m_itemButton);
    root->addWidget(itemBox);
    connect(m_itemButton, &QPushButton::clicked, this, &CustomGame::collectItem);

    setStyleSheet(commonGameStyleSheet());
}

void CustomGame::updateGame()
{
    if (m_finished || m_eventOpen)
        return;

    constexpr double tick = 0.1;
    m_elapsedSeconds += tick;

    if (m_exhaustedSeconds > 0.0) {
        m_exhaustedSeconds -= tick;
        m_mood = bounded(m_mood + 11.0 * tick, 0.0, 100.0);
        if (m_exhaustedSeconds <= 0.0) {
            m_mood = std::max(m_mood, 30.0);
            m_statusLabel->setText(tr("休息结束，可以继续复习了。"));
        }
    } else {
        m_mood = bounded(m_mood + 1.7 * tick, 0.0, 100.0);
    }

    for (SubjectState &subject : m_subjects) {
        if (subject.examScore >= 0)
            continue;
        if (subject.protectionSeconds > 0.0) {
            subject.protectionSeconds -= tick;
        } else {
            const double decayPerSecond = 0.22 + subject.config.difficulty * 0.11;
            subject.mastery = bounded(subject.mastery - decayPerSecond * tick, 0.0, 100.0);
        }
    }

    if (m_itemVisibleSeconds > 0.0) {
        m_itemVisibleSeconds -= tick;
        if (m_itemVisibleSeconds <= 0.0)
            hideItem();
    } else if (m_elapsedSeconds >= m_nextItemSeconds) {
        spawnItem();
    }

    processExams();
    if (m_finished)
        return;

    if (m_elapsedSeconds >= m_nextEventSeconds)
        showRandomEvent();

    refreshInterface();
}

void CustomGame::reviewSubject(int index)
{
    if (index < 0 || index >= m_subjects.size() || m_finished || m_exhaustedSeconds > 0.0)
        return;

    SubjectState &subject = m_subjects[index];
    if (subject.examScore >= 0)
        return;

    const double gain = std::max(1.0, 7.0 - subject.config.difficulty * 0.38 + m_mood / 35.0);
    const double moodCost = 0.9 + subject.config.difficulty * 0.9;
    subject.mastery = bounded(subject.mastery + gain, 0.0, 100.0);
    subject.protectionSeconds = subject.mastery >= 99.5 ? 2.0 : 0.35;
    m_mood = bounded(m_mood - moodCost, 0.0, 100.0);

    m_statusLabel->setText(
        tr("复习了 %1：掌握度 +%2，心情 -%3。")
            .arg(subject.config.name)
            .arg(gain, 0, 'f', 1)
            .arg(moodCost, 0, 'f', 1));

    if (m_mood <= 0.01) {
        m_exhaustedSeconds = 3.0;
        m_statusLabel->setText(tr("心情归零：学生开始摆烂，3 秒内无法复习。"));
    }
    refreshInterface();
}

void CustomGame::processExams()
{
    for (SubjectState &subject : m_subjects) {
        if (subject.examScore >= 0 || m_elapsedSeconds + 0.0001 < subject.config.examTimeSeconds)
            continue;

        const double maxLuckBonus = m_luck * 0.12;
        const double luckRoll = QRandomGenerator::global()->generateDouble() * maxLuckBonus;
        subject.examScore = qRound(bounded(subject.mastery * 0.94 + luckRoll, 0.0, 100.0));
        subject.reviewButton->setEnabled(false);
        subject.resultLabel->setText(tr("得分：%1").arg(subject.examScore));
        m_statusLabel->setText(
            tr("%1 开考！掌握度 %2，运气加成后得分 %3。")
                .arg(subject.config.name)
                .arg(subject.mastery, 0, 'f', 1)
                .arg(subject.examScore));
    }

    if (m_elapsedSeconds >= m_totalSeconds)
        finishGame();
}

void CustomGame::finishGame()
{
    if (m_finished)
        return;
    m_finished = true;
    m_timer->stop();
    hideItem();
    updateReviewButtons();

    int totalScore = 0;
    QString details;
    for (const SubjectState &subject : m_subjects) {
        totalScore += std::max(0, subject.examScore);
        details += tr("%1：%2 分\n").arg(subject.config.name).arg(subject.examScore);
    }
    const double average = m_subjects.isEmpty() ? 0.0
                                                : static_cast<double>(totalScore) / m_subjects.size();
    details += tr("\n平均分：%1\n最终运气值：%2")
                   .arg(average, 0, 'f', 1)
                   .arg(qRound(m_luck));

    showGameFinishedDialog(this, tr("期末周结束"), details);
}

void CustomGame::refreshInterface()
{
    m_timeline->setElapsed(m_elapsedSeconds);
    m_timeLabel->setText(
        tr("已过 %1 秒 / 共 %2 秒")
            .arg(std::min(m_elapsedSeconds, m_totalSeconds), 0, 'f', 1)
            .arg(m_totalSeconds, 0, 'f', 0));
    m_moodBar->setValue(qRound(m_mood));
    m_luckBar->setValue(qRound(m_luck));
    for (SubjectState &subject : m_subjects)
        subject.progress->setValue(qRound(subject.mastery));
    updateReviewButtons();
}

void CustomGame::updateReviewButtons()
{
    const bool canReview = !m_finished && m_exhaustedSeconds <= 0.0;
    for (SubjectState &subject : m_subjects)
        subject.reviewButton->setEnabled(canReview && subject.examScore < 0);
}

int CustomGame::randomActiveSubject() const
{
    QVector<int> active;
    for (int i = 0; i < m_subjects.size(); ++i) {
        if (m_subjects[i].examScore < 0)
            active.append(i);
    }
    if (active.isEmpty())
        return -1;
    return active.at(QRandomGenerator::global()->bounded(active.size()));
}

void CustomGame::spawnItem()
{
    m_itemSubject = randomActiveSubject();
    if (m_itemSubject < 0)
        return;

    const bool pastPaper = QRandomGenerator::global()->bounded(2) == 0;
    m_itemButton->setText(
        pastPaper ? tr("点击：%1 往年题").arg(m_subjects[m_itemSubject].config.name)
                  : tr("点击：%1 复习资料").arg(m_subjects[m_itemSubject].config.name));
    m_itemButton->setVisible(true);
    m_itemHint->setText(tr("发现有用资料！请在 2.5 秒内点击。"));
    m_itemVisibleSeconds = 2.5;
    m_nextItemSeconds = m_elapsedSeconds + 6.0 + QRandomGenerator::global()->bounded(5);
}

void CustomGame::hideItem()
{
    m_itemVisibleSeconds = 0.0;
    m_itemSubject = -1;
    if (m_itemButton)
        m_itemButton->setVisible(false);
    if (m_itemHint)
        m_itemHint->setText(tr("等待物品刷新……"));
}

void CustomGame::collectItem()
{
    if (m_itemSubject < 0 || m_itemSubject >= m_subjects.size())
        return;
    SubjectState &subject = m_subjects[m_itemSubject];
    const double bonus = 10.0 + QRandomGenerator::global()->bounded(7);
    subject.mastery = bounded(subject.mastery + bonus, 0.0, 100.0);
    subject.protectionSeconds = 1.0;
    m_statusLabel->setText(
        tr("抢到了 %1 的资料，掌握度 +%2！")
            .arg(subject.config.name)
            .arg(bonus, 0, 'f', 0));
    hideItem();
    refreshInterface();
}

void CustomGame::showRandomEvent()
{
    m_eventOpen = true;
    const int eventType = QRandomGenerator::global()->bounded(2);
    QMessageBox box(QMessageBox::Question, tr("突发事件"), QString(),
                    QMessageBox::Yes | QMessageBox::No, this);
    box.setDefaultButton(QMessageBox::No);

    if (eventType == 0) {
        box.setText(tr("期待已久的 3A 游戏发售了。要玩一会儿吗？"));
        box.setInformativeText(tr("玩：消耗 4 秒、所有未考试科目掌握度 -5、心情 +25；不玩：掌握度 +3、心情 -12。"));
        box.button(QMessageBox::Yes)->setText(tr("玩一会儿"));
        box.button(QMessageBox::No)->setText(tr("继续复习"));
        if (box.exec() == QMessageBox::Yes) {
            m_elapsedSeconds = std::min(m_totalSeconds, m_elapsedSeconds + 4.0);
            for (SubjectState &subject : m_subjects) {
                if (subject.examScore < 0)
                    subject.mastery = bounded(subject.mastery - 5.0, 0.0, 100.0);
            }
            m_mood = bounded(m_mood + 25.0, 0.0, 100.0);
            m_statusLabel->setText(tr("玩游戏放松了一会儿：时间流逝，但心情变好了。"));
        } else {
            for (SubjectState &subject : m_subjects) {
                if (subject.examScore < 0)
                    subject.mastery = bounded(subject.mastery + 3.0, 0.0, 100.0);
            }
            m_mood = bounded(m_mood - 12.0, 0.0, 100.0);
            m_statusLabel->setText(tr("抵住诱惑继续复习：掌握度提升，心情有所下降。"));
        }
    } else {
        box.setText(tr("校园志愿活动开始招募。要参加吗？"));
        box.setInformativeText(tr("参加：消耗 3 秒、运气 +20；不参加：继续按当前节奏复习。"));
        box.button(QMessageBox::Yes)->setText(tr("参加"));
        box.button(QMessageBox::No)->setText(tr("不参加"));
        if (box.exec() == QMessageBox::Yes) {
            m_elapsedSeconds = std::min(m_totalSeconds, m_elapsedSeconds + 3.0);
            m_luck = bounded(m_luck + 20.0, 0.0, 100.0);
            m_statusLabel->setText(tr("参加志愿活动：虽然花了时间，但运气值提高了。"));
        } else {
            m_statusLabel->setText(tr("没有参加活动，继续复习。"));
        }
    }

    m_nextEventSeconds = m_elapsedSeconds + 10.0 + QRandomGenerator::global()->bounded(7);
    m_eventOpen = false;
    processExams();
    if (!m_finished)
        refreshInterface();
}
