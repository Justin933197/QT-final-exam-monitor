#ifndef CUSTOMSETUPDIALOG_H
#define CUSTOMSETUPDIALOG_H

#include "customtypes.h"

#include <QDialog>
#include <QVector>

class QSpinBox;
class QTableWidget;

class CustomSetupDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CustomSetupDialog(QWidget *parent = nullptr);
    QVector<SubjectConfig> subjectConfigs() const;

private slots:
    void updateSubjectRows(int count);
    void validateAndAccept();

private:
    QSpinBox *m_subjectCount = nullptr;
    QTableWidget *m_subjectTable = nullptr;
};

#endif // CUSTOMSETUPDIALOG_H
