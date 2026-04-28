#ifndef DEFINECOMMON_H
#define DEFINECOMMON_H
#include <QString>
#include <QSharedMemory>
#include <QMap>

struct var
{
    QString name;
    QString type;
};
struct variable
{
    var var;
    QString Source;
    QString Sharing;
    QString LoggingGroup;
    QString ScanGroup;
    QString DeviceAddress;
    QString LogUserOperations;
};
typedef QSharedPointer<variable> SptrVariableHMI;

struct rawData
{
    QString name;
    QString type;
    QString address;
};
typedef QSharedPointer<rawData> SptrRawData;

struct rawDataApplication
{
    QString name;
    QString type;
    QString access;
    QString directAddress;
};
typedef QSharedPointer<rawDataApplication> SptrRawDataApplication;

struct scadaTag
{
    QString name;
    QString array;
    QString type;
    QString description;
    QString scope;
    QString UAExternal;
};
typedef QSharedPointer<scadaTag> SptrTagScada;

struct scadaAddress
{
    QString name;
    QString type;
    QString station;
    QString address;
};
typedef QSharedPointer<scadaAddress> SptrScadaAddress;

struct point
{
    int begin, end, current;
};

#endif
