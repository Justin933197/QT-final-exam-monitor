#include "customsetupdialog.h"
#include "gamestyle.h"

#include <QAbstractItemView>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QVBoxLayout>

CustomSetupDialog::CustomSetupDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("自定义模式设置"));
    resize(680, 470);
    setModal(true);
    setStyleSheet(commonGameStyleSheet());

    auto *root = new QVBoxLayout(this);
    auto *title = new QLabel(tr("创建你的期末周"), this);
    QFont titleFont = title->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    title->setFont(titleFont);
    root->addWidget(title);

    auto *hint = new QLabel(
        tr("请设置科目数量、难度系数和考试时间。考试时间表示从游戏开始起经过的秒数，"
           "必须按行递增。难度越高，初始掌握度越低、遗忘越快、复习消耗的心情越多。"),
        this);
    hint->setWordWrap(true);
    root->addWidget(hint);

    auto *form = new QFormLayout;
    m_subjectCount = new QSpinBox(this);
    m_subjectCount->setObjectName("subjectCountSpinBox");
    m_subjectCount->setRange(1, 10);
    m_subjectCount->setValue(4);
    form->addRow(tr("考试科目数量："), m_subjectCount);
    root->addLayout(form);

    m_subjectTable = new QTableWidget(this);
    m_subjectTable->setObjectName("subjectConfigTable");
    m_subjectTable->setColumnCount(3);
    m_subjectTable->setHorizontalHeaderLabels(
        {tr("考试科目名称"), tr("难度系数 (1-10)"), tr("考试时间（秒）")});
    m_subjectTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_subjectTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_subjectTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_subjectTable->verticalHeader()->setVisible(false);
    m_subjectTable->setSelectionMode(QAbstractItemView::NoSelection);
    root->addWidget(m_subjectTable, 1);

    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    buttons->button(QDialogButtonBox::Ok)->setObjectName("startCustomGameButton");
    buttons->button(QDialogButtonBox::Ok)->setText(tr("开始游戏"));
    buttons->button(QDialogButtonBox::Cancel)->setText(tr("取消"));
    root->addWidget(buttons);

    connect(m_subjectCount, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &CustomSetupDialog::updateSubjectRows);
    connect(buttons, &QDialogButtonBox::accepted,
            this, &CustomSetupDialog::validateAndAccept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    updateSubjectRows(m_subjectCount->value());
}

void CustomSetupDialog::updateSubjectRows(int count)
{
    const int oldCount = m_subjectTable->rowCount();
    m_subjectTable->setRowCount(count);

    for (int row = oldCount; row < count; ++row) {
        auto *nameEdit = new QLineEdit(tr("科目%1").arg(row + 1), m_subjectTable);
        nameEdit->setMaxLength(20);
        nameEdit->setObjectName(QStringLiteral("subjectName%1").arg(row + 1));

        auto *difficulty = new QDoubleSpinBox(m_subjectTable);
        difficulty->setRange(1.0, 10.0);
        difficulty->setSingleStep(0.5);
        difficulty->setDecimals(1);
        difficulty->setValue(qMin(3.0 + row * 0.5, 10.0));
        difficulty->setObjectName(QStringLiteral("subjectDifficulty%1").arg(row + 1));

        auto *examTime = new QSpinBox(m_subjectTable);
        examTime->setRange(5, 3600);
        examTime->setSuffix(tr(" 秒"));
        examTime->setValue(15 + row * 15);
        examTime->setObjectName(QStringLiteral("subjectExamTime%1").arg(row + 1));

        m_subjectTable->setCellWidget(row, 0, nameEdit);
        m_subjectTable->setCellWidget(row, 1, difficulty);
        m_subjectTable->setCellWidget(row, 2, examTime);
    }
}

QVector<SubjectConfig> CustomSetupDialog::subjectConfigs() const
{
    QVector<SubjectConfig> result;
    result.reserve(m_subjectTable->rowCount());
    for (int row = 0; row < m_subjectTable->rowCount(); ++row) {
        const auto *nameEdit = qobject_cast<QLineEdit *>(m_subjectTable->cellWidget(row, 0));
        const auto *difficulty = qobject_cast<QDoubleSpinBox *>(m_subjectTable->cellWidget(row, 1));
        const auto *examTime = qobject_cast<QSpinBox *>(m_subjectTable->cellWidget(row, 2));
        result.append({nameEdit ? nameEdit->text().trimmed() : QString(),
                       difficulty ? difficulty->value() : 1.0,
                       examTime ? examTime->value() : 5});
    }
    return result;
}

void CustomSetupDialog::validateAndAccept()
{
    const QVector<SubjectConfig> configs = subjectConfigs();
    int previousTime = 0;
    for (int row = 0; row < configs.size(); ++row) {
        if (configs[row].name.isEmpty()) {
            QMessageBox::warning(this, tr("设置不完整"),
                                 tr("第 %1 门考试的科目名称不能为空。").arg(row + 1));
            return;
        }
        if (configs[row].examTimeSeconds <= previousTime) {
            QMessageBox::warning(
                this, tr("考试时间无效"),
                tr("第 %1 门考试的时间必须晚于上一门考试（当前应大于 %2 秒）。")
                    .arg(row + 1)
                    .arg(previousTime));
            return;
        }
        previousTime = configs[row].examTimeSeconds;
    }
    accept();
}
