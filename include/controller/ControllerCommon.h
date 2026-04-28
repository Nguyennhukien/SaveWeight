#ifndef CONTROLLERCOMMON_H
#define CONTROLLERCOMMON_H

#include <QString>
#include <QDebug>
#include <include/common/defineCommon.h>

class ControllerCommon
{
public:
    ControllerCommon();

    static QString generate(const point *array, int count);

    static bool increamentMember(point *array, int count);
};

#endif // CONTROLLERCOMMON_H
