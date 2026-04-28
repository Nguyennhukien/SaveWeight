#ifndef APPENUM_H
#define APPENUM_H

#include <QObject>

class AppEnum : public QObject
{
    Q_OBJECT
    Q_ENUMS(typeData)
    Q_ENUMS(typeChoose)
public:
    AppEnum() {}
    virtual ~AppEnum() {}

    enum typeData {
        BOOL = 0,
        INT,
        UINT,
        DINT,
        UDINT,
        REAL,
    };
    enum typeChoose {
        HMI = 100,
        SCADA,
        KEPserver,
    };
};

#endif // APPENUM_H
