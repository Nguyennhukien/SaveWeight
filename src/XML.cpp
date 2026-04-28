#include "include/XML.h"
#include <QFile>

XML *XML::m_instance = nullptr;
XML::XML(QObject *parent)
    : QObject(parent)
{

}

XML::~XML() {}

XML *XML::getInstance()
{
    if(m_instance == nullptr) {
        m_instance = new XML();
    }
    return m_instance;
}

void XML::test()
{

    SptrVariableHMI var = SptrVariableHMI(new variable());
    var->var.name = "bool01";
    var->var.type = "INT";
    var->Source = "External";
    var->Sharing = "None";
    var->LoggingGroup = "None";
    var->ScanGroup = "ModbusEquipment01";
    var->DeviceAddress = "%MW5:X0";
    var->LogUserOperations = "Disabled";

    QList<SptrVariableHMI> list;
    list.append(var);
    var->var.name = "bool02";
    list.append(var);
    createVariable(list);
}

bool XML::createVariable(const QList<SptrVariableHMI> &data, const QString &path)
{
    if(data.size() < 1)
        return false;

    QDomDocument mXMl;
    QString instruction = R"(version="1.0" encoding="UTF-16")";
    /*
     * Remove QDomProcessingInstruction because
     * The file does not contain well formed XML : Wechseln zwischen aktueller und angegebener Verschlüsselung wird nicht unterstützt.
     * https://microsoft.public.de.vb.narkive.com/ksnVxNf6/xml-parsen-bringt-wechseln-zwischen-aktueller-und-angegebener-verschlusselung
     */
    //QDomProcessingInstruction declaration = mXMl.createProcessingInstruction("xml",  "version=\"1.0\" encoding=\"UTF-16\"");
    //mXMl.appendChild(declaration);
    QDomElement VariableData = mXMl.createElement("VariableData");
    VariableData.setAttribute("version", "5.1");
    mXMl.appendChild(VariableData);

    for (int i = 0; i < data.size(); ++i) {
        QDomElement xmlVariable = mXMl.createElement("Variable");
        xmlVariable.setAttribute("name", data.at(i)->var.name);
        xmlVariable.setAttribute("type", data.at(i)->var.type);


        QDomElement xmlSource = mXMl.createElement("Source");
        QDomText xmlDomTextSource = mXMl.createTextNode(data.at(i)->Source);
        xmlSource.appendChild(xmlDomTextSource);
        xmlVariable.appendChild(xmlSource);

        QDomElement xmlSharing = mXMl.createElement("Sharing");
        QDomText xmlDomTextSharing = mXMl.createTextNode(data.at(i)->Sharing);
        xmlSharing.appendChild(xmlDomTextSharing);
        xmlVariable.appendChild(xmlSharing);

        QDomElement xmlLoggingGroup = mXMl.createElement("LoggingGroup");
        QDomText xmlDomTextLoggingGroup = mXMl.createTextNode(data.at(i)->LoggingGroup);
        xmlLoggingGroup.appendChild(xmlDomTextLoggingGroup);
        xmlVariable.appendChild(xmlLoggingGroup);

        QDomElement xmlScanGroup = mXMl.createElement("ScanGroup");
        QDomText xmlDomTextScanGroup = mXMl.createTextNode(data.at(i)->ScanGroup);
        xmlScanGroup.appendChild(xmlDomTextScanGroup);
        xmlVariable.appendChild(xmlScanGroup);

        QDomElement xmlDeviceAddress = mXMl.createElement("DeviceAddress");
        QDomText xmlDomTextDeviceAddress = mXMl.createTextNode(data.at(i)->DeviceAddress);
        xmlDeviceAddress.appendChild(xmlDomTextDeviceAddress);
        xmlVariable.appendChild(xmlDeviceAddress);

        QDomElement xmlLogUserOperations = mXMl.createElement("LogUserOperations");
        QDomText xmlDomTextLogUserOperations = mXMl.createTextNode(data.at(i)->LogUserOperations);
        xmlLogUserOperations.appendChild(xmlDomTextLogUserOperations);
        xmlVariable.appendChild(xmlLogUserOperations);

        VariableData.appendChild(xmlVariable);
    }
    QFile mFile(path);
    if(mFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream stream(&mFile);
        stream << mXMl.toString();
        mFile.close();
    }

    return true;
}

bool XML::createVariableScadaTag(const QList<SptrTagScada> &data, bool createFile, const QString &path)
{
    QString text = "";
    qInfo() << "XML::createVariableScadaTag: " << data.length();
    for (int i = 0; i < data.length(); ++i) {
        text += data.at(i)->name + ",";
        text += data.at(i)->array + ",";
        text += data.at(i)->type + ",";
        text += data.at(i)->description + ",";
        text += data.at(i)->scope + ",";
        text += data.at(i)->UAExternal + "\n";
    }

    QFile mFile(path);
    if(createFile) {
        if(mFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream stream(&mFile);
            stream << text;
            mFile.close();
        } else {
            return false;
        }
        m_resultScadaTag = "";
    } else {
        m_resultScadaTag = text;
    }

    qInfo() << "XML::createVariableScadaTag: success";
    return true;
}

bool XML::createVariableScadaAddress(const QList<SptrScadaAddress> &data, bool createFile, const QString &path)
{
    QString text = "";
    qInfo() << "XML::createVariableScadaAddress: " << data.length();
    for (int i = 0; i < data.length(); ++i) {
        text += data.at(i)->name + ",";
        text += data.at(i)->station + ",";
        text += data.at(i)->address + "\n";
    }

    QFile mFile(path);
    if(createFile) {
        if(mFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream stream(&mFile);
            stream << text;
            mFile.close();
        } else {
            return false;
        }
    } else {
        m_resultScadaAddress = text;
    }

    qInfo() << "XML::createVariableScadaAddress: success";
    return true;
}

QString XML::getStringScadaTag()
{
    return m_resultScadaTag + "\n\n\n" + m_resultScadaAddress;
}

QString XML::getResultScadaTag() const
{
    return m_resultScadaTag;
}

QString XML::getResultScadaAddress() const
{
    return m_resultScadaAddress;
}

