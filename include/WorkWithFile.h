#ifndef WORKWITHFILE
#define WORKWITHFILE

#include <QObject>
#include "include/common/defineCommon.h"
#include "include/controller/controllerconvertaddress.h"
#include <QList>
#include <QtXml>

class WorkWithFile
{
public:
    WorkWithFile();
    virtual ~WorkWithFile();

    static WorkWithFile *getInstance();

    void test();
    void init();
    QList<SptrRawData> readFileRawData(const QString &pathFile);
    QList<SptrRawData> readInputRawData(const QString &pathFile);
    QList<SptrVariableHMI> convertRawDataToStructData(const QList<SptrRawData> &listRawData);
    QList<SptrVariableHMI> convertRawDataToStructData(const QList<SptrRawDataApplication> &listRawData);
    QList<SptrTagScada> convertRawDataToScadaTagStructData(const QList<SptrVariableHMI> &listVariable);
    QList<SptrTagScada> convertRawDataToScadaTagStructData(const QList<SptrRawData> &listVariable);
    QList<SptrScadaAddress> convertRawDataToScadaAddressStructData(const QList<SptrVariableHMI> &listVariable);
    QList<SptrScadaAddress> convertRawDataToScadaAddressStructData(const QList<SptrRawData> &listVariable);
    bool checkDulicateAddress(const QList<SptrVariableHMI> &listVar, QString &addressDulication);
    bool checkDulicateAddress(const QList<SptrRawData> &listVar, QString &addressDulication);

    QList<SptrRawDataApplication> readFileRawDataXML(const QString &pathFile);

    bool savePath(QString pathTxt, QString pathXml);

    QString convertAddressPlcToKEPserver(const QString &address, const QString &dataType);


    friend ControllerConvertAddress;
private:
    static WorkWithFile *m_instance;
    QString convertAddressPlcToHMI(const QString &type, const QString &address);

    QString convertAddressHmiToScada(const QString &type, const QString &address);
    QString convertAddressPlcToScada(const QString &dataType, const QString &address);
    QString convertTypePLCToScada(const QString &dataType);
    QList<QString> convertArrayAddress(const QString &type, const QString &address, const int count);
    void processNodeList(const QDomNodeList& nodeList);     // not use
    void processDataInit(const QDomElement& dataInit);      // not use
    QList<SptrRawData> convertSptrRawDataApplicationToSptrRawData(QList<SptrRawDataApplication> listData);
    QString convertType(QString type);
    QList<SptrVariableHMI> createVariableFromArray(SptrRawData data);


    QString m_pathDataInit;

};

#endif
