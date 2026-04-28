#include "include/controller/ControllerConvertAddress.h"
#include "include/WorkWithFile.h"
#include <QDebug>

ControllerConvertAddress *ControllerConvertAddress::m_instance = nullptr;
ControllerConvertAddress::ControllerConvertAddress()
    : m_type(AppEnum::BOOL)
    , m_textOutput("")
    , m_typeChoose(AppEnum::HMI)

{

}

ControllerConvertAddress::~ControllerConvertAddress()
{
    if(m_instance != nullptr) {
        delete m_instance;
        m_instance = nullptr;
    }
}

ControllerConvertAddress *ControllerConvertAddress::getInstance()
{
    if(m_instance == nullptr) {
        m_instance = new ControllerConvertAddress();
    }
    return m_instance;
}

void ControllerConvertAddress::setType(AppEnum::typeData type)
{
    //qInfo() << "ControllerConvertAddress::setType: " << type;
    if (m_type == type)
        return;

    m_type = type;
    emit typeChanged(m_type);
}

AppEnum::typeData ControllerConvertAddress::type() const
{
    return m_type;
}

void ControllerConvertAddress::convert(QString textInput)
{
    QString resultHMI = WorkWithFile::getInstance()->convertAddressPlcToHMI(convertData(m_type), textInput);
    QString resultScada = WorkWithFile::getInstance()->convertAddressPlcToScada(convertData(m_type), textInput);
    qInfo() << "ControllerConvertAddress::convert: " << resultHMI;
    setTextOutput(resultHMI);
    setTextOutputAddrScada(resultScada);
}

QString ControllerConvertAddress::textOutput() const
{
    return m_textOutput;
}

AppEnum::typeChoose ControllerConvertAddress::typeChoose() const
{
    return m_typeChoose;
}

QString ControllerConvertAddress::textOutputAddrScada() const
{
    return m_textOutputAddrScada;
}

void ControllerConvertAddress::setTextOutput(QString textOutput)
{
    if (m_textOutput == textOutput)
        return;

    m_textOutput = textOutput;
    emit textOutputChanged(m_textOutput);
}

QString ControllerConvertAddress::convertData(AppEnum::typeData type)
{
    switch (type) {
    case AppEnum::BOOL:
        return "BOOL";
    case AppEnum::INT:
        return "INT";
    case AppEnum::UINT:
        return "UINT";
    case AppEnum::DINT:
        return "DINT";
    case AppEnum::UDINT:
        return "UDINT";
    case AppEnum::REAL:
        return "REAL";
    default:
        return "";
    }
}

void ControllerConvertAddress::setTypeChoose(AppEnum::typeChoose typeChoose)
{
    qInfo() << "ControllerConvertAddress::setTypeChoose: " << typeChoose;

    if (m_typeChoose == typeChoose)
        return;

    m_typeChoose = typeChoose;
    emit typeChooseChanged(m_typeChoose);
}

void ControllerConvertAddress::setTextOutputAddrScada(QString textOutputAddrScada)
{
    if (m_textOutputAddrScada == textOutputAddrScada)
        return;

    m_textOutputAddrScada = textOutputAddrScada;
    emit textOutputAddrScadaChanged(m_textOutputAddrScada);
}
