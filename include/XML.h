#ifndef XML_H
#define XML_H

#include <QObject>
#include <QDebug>
#include <QtXml>
#include "include/common/defineCommon.h"
#include <QList>

class XML : public QObject
{
    Q_OBJECT
public:
    XML(QObject *parent = nullptr);
    virtual ~XML();

    static XML *getInstance();

    void test();

    bool createVariable(const QList<SptrVariableHMI> &data, const QString &path = "variable.xml");
    bool createVariableScadaTag(const QList<SptrTagScada> &data, bool createFile, const QString &path = "variable.txt");
    bool createVariableScadaAddress(const QList<SptrScadaAddress> &data, bool createFile, const QString &path = "variable.txt");

    QString getStringScadaTag();
    QString getResultScadaTag() const;
    QString getResultScadaAddress() const;

private:
    static XML *m_instance;
    QString m_resultScadaTag;
    QString m_resultScadaAddress;
};

#endif      // XML_H
