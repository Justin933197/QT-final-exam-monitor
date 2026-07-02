#include "presetgamefeatures.h"

#include <QAbstractButton>
#include <QDialog>
#include <QLabel>
#include <QMessageBox>
#include <QProgressBar>
#include <QPushButton>
#include <QRandomGenerator>
#include <QTimer>

#include <algorithm>

namespace {
struct Effect
{
    int allSubjects = 0;
    int randomSubject = 0;
    int mood = 0;
    int luck = 0;
};

struct EventContent
{
    QString question;
    QString detail;
    QString yesText;
    QString noText;
    QString yesResult;
    QString noResult;
    Effect yesEffect;
    Effect noEffect;
};

struct ItemContent
{
    QString name;
    QString result;
    Effect effect;
};

const QVector<EventContent> &eventContents()
{
    static const QVector<EventContent> contents = {
        {QObject::tr("期待已久的 3A 游戏发售了，要玩一会儿吗？"),
         QObject::tr("玩游戏会放松心情，但会耽误复习；拒绝诱惑则会有些郁闷。"),
         QObject::tr("玩一会儿"), QObject::tr("继续复习"),
         QObject::tr("玩游戏放松了一会儿：心情提高，但掌握度有所下降。"),
         QObject::tr("抵住了游戏诱惑：掌握度提高，但心情下降。"),
         {-5, 0, 22, 0}, {2, 0, -10, 0}},
        {QObject::tr("校园志愿活动开始招募，要参加吗？"),
         QObject::tr("参加活动会消耗精力，但可能积累好运。"),
         QObject::tr("参加"), QObject::tr("不参加"),
         QObject::tr("参加了志愿活动，运气值明显提高。"),
         QObject::tr("留在自习室继续复习。"),
         {0, 0, -5, 18}, {1, 0, 0, 0}},
        {QObject::tr("室友邀请你去吃夜宵，要一起去吗？"),
         QObject::tr("夜宵能改善心情，但会打断当前复习节奏。"),
         QObject::tr("一起去"), QObject::tr("婉拒"),
         QObject::tr("夜宵让心情变好，但随机一科有所遗忘。"),
         QObject::tr("继续学习，随机一科掌握度提高。"),
         {0, -4, 16, 0}, {0, 4, -4, 0}},
        {QObject::tr("老师临时发布了一份考试重点，要立即查看吗？"),
         QObject::tr("重点资料可能直接帮助一门科目。"),
         QObject::tr("立即查看"), QObject::tr("稍后再看"),
         QObject::tr("及时查看重点，随机一科掌握度大幅提高。"),
         QObject::tr("错过了最佳阅读时间，只获得少量提升。"),
         {0, 13, 3, 0}, {0, 3, 0, 0}},
        {QObject::tr("图书馆只剩最后一个座位，要冲过去吗？"),
         QObject::tr("抢座成功能提高整体效率，但过程有些疲惫。"),
         QObject::tr("去抢座"), QObject::tr("留在宿舍"),
         QObject::tr("抢到了座位，所有科目的掌握度提高。"),
         QObject::tr("在宿舍休息了一下，心情有所恢复。"),
         {4, 0, -6, 0}, {0, 0, 8, 0}},
        {QObject::tr("身体有些不舒服，要先休息一下吗？"),
         QObject::tr("休息能恢复心情；硬撑可以继续推进一门科目。"),
         QObject::tr("先休息"), QObject::tr("继续坚持"),
         QObject::tr("休息后精神恢复，但所有科目略有遗忘。"),
         QObject::tr("坚持复习，随机一科提高，但心情下降。"),
         {-3, 0, 24, 0}, {0, 6, -12, 0}},
        {QObject::tr("同学邀请你加入临时学习小组，要加入吗？"),
         QObject::tr("合作复习能全面查漏补缺，也可能带来好运。"),
         QObject::tr("加入"), QObject::tr("独自复习"),
         QObject::tr("学习小组效果不错，整体掌握度和运气提高。"),
         QObject::tr("独自专攻一科，随机一科提高更多。"),
         {5, 0, -3, 6}, {0, 9, 0, 0}},
        {QObject::tr("自习室突然停电，要提前离开吗？"),
         QObject::tr("离开可以放松；留下用应急灯还能继续复习。"),
         QObject::tr("提前离开"), QObject::tr("留下复习"),
         QObject::tr("意外休息让心情和运气都有所提高。"),
         QObject::tr("借着应急灯继续学习，随机一科提高。"),
         {0, 0, 12, 8}, {0, 5, -5, 0}},
        {QObject::tr("家人打来电话，要接听吗？"),
         QObject::tr("聊聊天能稳定心情；不接电话可以保持复习节奏。"),
         QObject::tr("接听"), QObject::tr("稍后回复"),
         QObject::tr("和家人聊过后，心情明显恢复。"),
         QObject::tr("保持专注，所有科目获得少量提升。"),
         {0, 0, 14, 0}, {2, 0, -5, 0}},
        {QObject::tr("考试安排临时调整，要重新制定计划吗？"),
         QObject::tr("重新规划可能带来好运，但会短暂打乱知识结构。"),
         QObject::tr("重新规划"), QObject::tr("保持原计划"),
         QObject::tr("新计划更加灵活，运气提高但掌握度略有波动。"),
         QObject::tr("坚持原计划，随机一科继续稳步提高。"),
         {-2, 0, 0, 12}, {0, 6, -4, 0}}
    };
    return contents;
}

const QVector<ItemContent> &itemContents()
{
    static const QVector<ItemContent> contents = {
        {QObject::tr("往年真题"), QObject::tr("找到往年真题，随机一科掌握度 +15。"), {0, 15, 0, 0}},
        {QObject::tr("老师重点"), QObject::tr("获得老师划出的重点，随机一科掌握度 +13。"), {0, 13, 0, 0}},
        {QObject::tr("学霸笔记"), QObject::tr("借到学霸笔记，随机一科掌握度 +12。"), {0, 12, 0, 0}},
        {QObject::tr("冰咖啡"), QObject::tr("喝下咖啡，心情值 +18。"), {0, 0, 18, 0}},
        {QObject::tr("幸运锦鲤"), QObject::tr("转发锦鲤，运气值 +16。"), {0, 0, 0, 16}},
        {QObject::tr("错题本"), QObject::tr("翻到关键错题，随机一科掌握度 +10。"), {0, 10, 0, 0}},
        {QObject::tr("速记卡片"), QObject::tr("使用速记卡片，随机一科 +9，心情 +4。"), {0, 9, 4, 0}},
        {QObject::tr("能量饮料"), QObject::tr("补充能量，所有科目 +2，心情 +12。"), {2, 0, 12, 0}},
        {QObject::tr("疑似原题"), QObject::tr("发现疑似原题，随机一科 +8，运气 +20。"), {0, 8, 0, 20}},
        {QObject::tr("自习室座位"), QObject::tr("抢到安静座位，所有科目掌握度 +4。"), {4, 0, 0, 0}}
    };
    return contents;
}

int boundedValue(int value)
{
    return std::max(0, std::min(value, 100));
}
}

PresetGameFeatures::PresetGameFeatures(QDialog *dialog, int subjectCount)
    : QObject(dialog), m_dialog(dialog)
{
    for (int i = 1; i <= subjectCount; ++i) {
        if (auto *bar = dialog->findChild<QProgressBar *>(QStringLiteral("subject%1").arg(i)))
            m_subjectBars.append(bar);
    }
    m_moodBar = dialog->findChild<QProgressBar *>("mood_value");
    m_luckBar = dialog->findChild<QProgressBar *>("lucky_value");
    m_statusLabel = dialog->findChild<QLabel *>("unifiedStatusLabel");
    m_eventHint = dialog->findChild<QLabel *>("presetEventHint");
    m_itemHint = dialog->findChild<QLabel *>("presetItemHint");
    m_itemButton = dialog->findChild<QPushButton *>("presetItemButton");

    m_itemTimer = new QTimer(this);
    m_itemTimer->setSingleShot(true);
    m_itemExpiryTimer = new QTimer(this);
    m_itemExpiryTimer->setSingleShot(true);
    m_eventTimer = new QTimer(this);
    m_eventTimer->setSingleShot(true);
    connect(m_itemTimer, &QTimer::timeout, this, [this] { spawnItem(); });
    connect(m_itemExpiryTimer, &QTimer::timeout, this, [this] { hideItem(); });
    connect(m_eventTimer, &QTimer::timeout, this, [this] { showEvent(); });
    if (m_itemButton)
        connect(m_itemButton, &QPushButton::clicked, this, [this] { collectItem(); });

    scheduleNextItem();
    scheduleNextEvent();
}

void PresetGameFeatures::stop()
{
    m_stopped = true;
    m_itemTimer->stop();
    m_itemExpiryTimer->stop();
    m_eventTimer->stop();
    hideItem();
}

QString PresetGameFeatures::scoreSummary() const
{
    const int luck = m_luckBar ? m_luckBar->value() : 0;
    int total = 0;
    QString details;
    for (int i = 0; i < m_subjectBars.size(); ++i) {
        const int maxBonus = qRound(luck * 0.12);
        const int bonus = maxBonus > 0 ? QRandomGenerator::global()->bounded(maxBonus + 1) : 0;
        const int score = boundedValue(qRound(m_subjectBars[i]->value() * 0.94) + bonus);
        total += score;
        details += QObject::tr("科目%1：%2 分\n").arg(i + 1).arg(score);
    }
    const double average = m_subjectBars.isEmpty()
                               ? 0.0
                               : static_cast<double>(total) / m_subjectBars.size();
    details += QObject::tr("\n总分：%1 / %2\n平均分：%3\n最终运气值：%4")
                   .arg(total)
                   .arg(m_subjectBars.size() * 100)
                   .arg(average, 0, 'f', 1)
                   .arg(luck);
    return details;
}

void PresetGameFeatures::scheduleNextItem()
{
    if (!m_stopped)
        m_itemTimer->start(3500 + QRandomGenerator::global()->bounded(3500));
}

void PresetGameFeatures::spawnItem()
{
    if (m_stopped || !m_itemButton)
        return;
    m_currentItem = takeRandomIndex(m_remainingItems, itemContents().size());
    m_itemButton->setText(QObject::tr("点击获取：%1").arg(itemContents()[m_currentItem].name));
    m_itemButton->setVisible(true);
    if (m_itemHint)
        m_itemHint->setText(QObject::tr("物品即将消失，请快速点击！"));
    m_itemExpiryTimer->start(2600);
}

void PresetGameFeatures::collectItem()
{
    if (m_currentItem < 0 || m_currentItem >= itemContents().size())
        return;
    const ItemContent &item = itemContents()[m_currentItem];
    applyEffect(item.effect.allSubjects, item.effect.randomSubject,
                item.effect.mood, item.effect.luck);
    setStatus(item.result);
    hideItem();
}

void PresetGameFeatures::hideItem()
{
    m_itemExpiryTimer->stop();
    m_currentItem = -1;
    if (m_itemButton)
        m_itemButton->setVisible(false);
    if (m_itemHint)
        m_itemHint->setText(QObject::tr("等待物品刷新……"));
    scheduleNextItem();
}

void PresetGameFeatures::scheduleNextEvent()
{
    if (!m_stopped)
        m_eventTimer->start(7000 + QRandomGenerator::global()->bounded(5000));
}

void PresetGameFeatures::showEvent()
{
    if (m_stopped)
        return;
    m_dialog->setProperty("presetEventOpen", true);
    const int index = takeRandomIndex(m_remainingEvents, eventContents().size());
    const EventContent &event = eventContents()[index];
    if (m_eventHint)
        m_eventHint->setText(event.question);

    QMessageBox box(QMessageBox::Question, QObject::tr("突发事件"),
                    event.question, QMessageBox::Yes | QMessageBox::No, m_dialog);
    box.setInformativeText(event.detail);
    box.button(QMessageBox::Yes)->setText(event.yesText);
    box.button(QMessageBox::No)->setText(event.noText);
    box.setDefaultButton(QMessageBox::No);
    if (box.exec() == QMessageBox::Yes) {
        applyEffect(event.yesEffect.allSubjects, event.yesEffect.randomSubject,
                    event.yesEffect.mood, event.yesEffect.luck);
        setStatus(event.yesResult);
        if (m_eventHint)
            m_eventHint->setText(event.yesResult);
    } else {
        applyEffect(event.noEffect.allSubjects, event.noEffect.randomSubject,
                    event.noEffect.mood, event.noEffect.luck);
        setStatus(event.noResult);
        if (m_eventHint)
            m_eventHint->setText(event.noResult);
    }
    m_dialog->setProperty("presetEventOpen", false);
    scheduleNextEvent();
}

void PresetGameFeatures::applyEffect(int allSubjects, int randomSubject, int mood, int luck)
{
    if (allSubjects != 0) {
        for (QProgressBar *bar : m_subjectBars)
            bar->setValue(boundedValue(bar->value() + allSubjects));
    }
    if (randomSubject != 0) {
        const int index = randomSubjectIndex();
        if (index >= 0)
            m_subjectBars[index]->setValue(
                boundedValue(m_subjectBars[index]->value() + randomSubject));
    }
    if (m_moodBar && mood != 0)
        m_moodBar->setValue(boundedValue(m_moodBar->value() + mood));
    if (m_luckBar && luck != 0)
        m_luckBar->setValue(boundedValue(m_luckBar->value() + luck));
}

int PresetGameFeatures::takeRandomIndex(QVector<int> &remaining, int contentCount) const
{
    if (remaining.isEmpty()) {
        remaining.reserve(contentCount);
        for (int i = 0; i < contentCount; ++i)
            remaining.append(i);
    }
    const int position = QRandomGenerator::global()->bounded(remaining.size());
    return remaining.takeAt(position);
}

int PresetGameFeatures::randomSubjectIndex() const
{
    return m_subjectBars.isEmpty()
               ? -1
               : QRandomGenerator::global()->bounded(m_subjectBars.size());
}

void PresetGameFeatures::setStatus(const QString &text)
{
    if (m_statusLabel)
        m_statusLabel->setText(text);
}
