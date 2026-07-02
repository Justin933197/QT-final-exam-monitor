#ifndef CUSTOMTYPES_H
#define CUSTOMTYPES_H

#include <QString>

struct SubjectConfig
{
    QString name;
    double difficulty = 1.0;
    int examTimeSeconds = 20;
};

#endif // CUSTOMTYPES_H
