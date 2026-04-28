#include "include/controller/Controller.h"
#include "include/WorkWithFile.h"
#include "include/XML.h"
#include <QDir>

Controller *Controller::m_instance = nullptr;
Controller::Controller(QObject *parent)
    : QObject(parent)
    , m_path(QDir::currentPath()+"/global.txt")
    , m_scanGroup("ModbusEquipment01")
    , m_station("192.168.1.2")
    , m_prefix("prefix")
{
    //qInfo() << "Controller::Controller" << m_path;
    QObject::connect(this, SIGNAL(pathXmlChanged(QString)), this, SLOT(pathXMLChange(QString)));
}

Controller::~Controller()
{
    if(m_instance != nullptr){
        delete m_instance;
        m_instance = nullptr;
    }
}

Controller *Controller::getInstance()
{
    if(m_instance == nullptr) {
        m_instance = new Controller();
    }
    return m_instance;
}

bool Controller::createFromTxt()
{
    QString path = m_pathTxt;
    QString addressDulication;
    QList<SptrRawData> listRawData = WorkWithFile::getInstance()->readFileRawData(path);
    QList<SptrVariableHMI> var = WorkWithFile::getInstance()->convertRawDataToStructData(listRawData);
    if(WorkWithFile::getInstance()->checkDulicateAddress(var, addressDulication)) {
        setAddressDulication(addressDulication);
        return false;
    } else {
        setAddressDulication("");
    }
    QStringList list = path.split(".");
    QString pathXML = path.remove(list.last());
    QString dateTime = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    pathXML = pathXML.remove(pathXML.length()-1,1) + "_" + dateTime + ".xml";



    if(ControllerConvertAddress::getInstance()->typeChoose() == AppEnum::HMI) {
        return XML::getInstance()->createVariable(var, pathXML);
    } else if(ControllerConvertAddress::getInstance()->typeChoose() == AppEnum::SCADA) {
        QList<SptrTagScada> varScadaTag = WorkWithFile::getInstance()->convertRawDataToScadaTagStructData(listRawData);
        QList<SptrScadaAddress> varScadaAddress = WorkWithFile::getInstance()->convertRawDataToScadaAddressStructData(listRawData);
        QString path = pathXML;
        QString pathScadaTag = pathXML.replace(".xml", "_Tag.txt");
        QString pathScadaAddress = path.replace(".xml", "_Add.txt");
        bool create1 = XML::getInstance()->createVariableScadaTag(varScadaTag, true, pathScadaTag);
        bool create2 = XML::getInstance()->createVariableScadaAddress(varScadaAddress, true, pathScadaAddress);
        return create1 and create2;
    } else {
        return false;
    }

}

bool Controller::createFromXML()
{
    QString path = m_pathXml;
    QString addressDulication;
    QList<SptrRawDataApplication> rawDataApplication = WorkWithFile::getInstance()->readFileRawDataXML(path);
    QList<SptrRawData> listRawData = convertRawDataApplicationToRawData(rawDataApplication);
    QList<SptrVariableHMI> var = WorkWithFile::getInstance()->convertRawDataToStructData(rawDataApplication);
    if(WorkWithFile::getInstance()->checkDulicateAddress(var, addressDulication)) {
        setAddressDulication(addressDulication);
        return false;
    } else {
        setAddressDulication("");
    }
    QStringList list = path.split(".");
    QString pathXML = path.remove(list.last());
    QString dateTime = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    pathXML = pathXML.remove(pathXML.length()-1,1) + "_" + dateTime + ".xml";

    //qInfo() << "Controller::createFromXML() " << QTime::currentTime().toString(HHmmss);
    //qInfo() << "Controller::createFromXML() 2 " << QDate::currentDate().toString("yyyyMMdd");

    if(ControllerConvertAddress::getInstance()->typeChoose() == AppEnum::HMI) {
        return XML::getInstance()->createVariable(var, pathXML);
    } else if(ControllerConvertAddress::getInstance()->typeChoose() == AppEnum::SCADA) {
        QList<SptrTagScada> varScadaTag = WorkWithFile::getInstance()->convertRawDataToScadaTagStructData(listRawData);
        QList<SptrScadaAddress> varScadaAddress = WorkWithFile::getInstance()->convertRawDataToScadaAddressStructData(listRawData);
        QString path = pathXML;
        QString pathScadaTag = pathXML.replace(".xml", "_Tag.txt");
        QString pathScadaAddress = path.replace(".xml", "_Add.txt");
        bool create1 = XML::getInstance()->createVariableScadaTag(varScadaTag, true, pathScadaTag);
        bool create2 = XML::getInstance()->createVariableScadaAddress(varScadaAddress, true, pathScadaAddress);
        return create1 and create2;
    } else {
        return false;
    }
}

bool Controller::createTextToText(int type, QString data)
{
    /*      KEPServer
     * Tag Name	Address	Data Type	Respect Data Type	Client Access	Scan Rate
        int01	401000	Short	1	R/W	100
        int02	401001	Short	1	R/W	100
        int03	401002	Short	1	R/W	100
        int04	401003	Short	1	R/W	100
        int05	401004	Short	1	R/W	100
    PLC
        bool01		    		AT %MX2017.6: BOOL := FALSE;
        bool02		    		AT %MX2017.7: BOOL := FALSE;
        int01		    		AT %MW1200: INT := 0;
        int02		    		AT %MW1201: INT := 0;
        uint01		    		AT %MW1202: UINT := 0;
        uint02		    		AT %MW1203: UINT := 0;
        dint01		    		AT %MD1100: DINT := 0;
        dint02		    		AT %MD1101: DINT := 0;
        udint01		    		AT %MD1102: UDINT := 0;
        udint02		    		AT %MD1103: UDINT := 0;
        real01		    		AT %MD1104: REAL := 0;
        real02					AT %MD1105: REAL := 0;
    Kep server      offset 400000
        bool01	401009.14	Boolean	1	R/W	100
        bool02	401009.15	Boolean	1	R/W	100
        int01	401201      Short	1	R/W	100
        int02	401202      Short	1	R/W	100
        uint01	401203      Word	1	R/W	100
        uint02	401204      Word	1	R/W	100

        dint01	402201      Long	1	R/W	100
        dint02	402203      Long	1	R/W	100
        udint01	402205      DWord	1	R/W	100
        udint02	402207      DWord	1	R/W	100

        real01	402209      Float	1	R/W	100
        real02	402211      Float	1	R/W	100
     * */

    QString addressDulication;
    QList<SptrRawData> listRawData = WorkWithFile::getInstance()->readInputRawData(data);


    if(type == AppEnum::KEPserver) {
        if(WorkWithFile::getInstance()->checkDulicateAddress(listRawData, addressDulication)) {
            setAddressDulication(addressDulication);
            qDebug() << "createTextToText: 1";
            return false;
        } else {
            qDebug() << "createTextToText: 2";
            setAddressDulication("");
        }

        QString textConverted = createOutputTextKEPserver(listRawData);
        qDebug() << "createTextToText: textConverted " << textConverted;
        setOutputText(textConverted);
        QString textScadaAndKepServer = createOutputTextScadaAndKEPServer(listRawData);
        setOutputText2(textScadaAndKepServer);

        return true;
    } else if (type == AppEnum::HMI) {
        return false;
    } else if (type == AppEnum::SCADA) {
        QList<SptrVariableHMI> var = WorkWithFile::getInstance()->convertRawDataToStructData(listRawData);
        QList<SptrTagScada> varScadaTag = WorkWithFile::getInstance()->convertRawDataToScadaTagStructData(listRawData);
        QList<SptrScadaAddress> varScadaAddress = WorkWithFile::getInstance()->convertRawDataToScadaAddressStructData(listRawData);

        bool create1 = XML::getInstance()->createVariableScadaTag(varScadaTag, false);
        bool create2 = XML::getInstance()->createVariableScadaAddress(varScadaAddress, false);
        //setOutputText(XML::getInstance()->getStringScadaTag());
        setOutputText(XML::getInstance()->getResultScadaTag());
        setOutputText2(XML::getInstance()->getResultScadaAddress());
        return create1 and create2;
    }

    return false;
}

void Controller::getBrowser()
{

}

bool Controller::savePath()
{
    qInfo() << "Controller::savePath " << m_pathTxt << '\n' << m_pathXml;
    return WorkWithFile::getInstance()->savePath(m_pathTxt, m_pathXml);
}

QString Controller::path() const
{
    return m_path;
}

QString Controller::scanGroup() const
{
    return m_scanGroup;
}

QString Controller::pathTxt() const
{
    return m_pathTxt;
}

QString Controller::pathXml() const
{
    return m_pathXml;
}

QString Controller::pathFolderTxt() const
{
    return m_pathFolderTxt;
}

QString Controller::pathFolderXml() const
{
    return m_pathFolderXml;
}

QString Controller::station() const
{
    return m_station;
}

QString Controller::prefix() const
{
    return m_prefix;
}

QString Controller::addressDulication() const
{
    return m_addressDulication;
}

bool Controller::isCheckAddressDulication() const
{
    return m_isCheckAddressDulication;
}

QString Controller::outputText() const
{
    return m_outputText;
}

QString Controller::inputText() const
{
    return m_inputText;
}

QString Controller::outputText2() const
{
    return m_outputText2;
}

QString Controller::outputText3() const
{
    return m_outputText3;
}

void Controller::pathXMLChange(QString path)
{
    qInfo() << "Controller::pathXMLChange() " << path;
}

void Controller::setStation(QString station)
{
    if (m_station == station)
        return;

    m_station = station;
    emit stationChanged(m_station);
}

void Controller::setPrefix(QString prefix)
{
    if (m_prefix == prefix)
        return;

    m_prefix = prefix;
    emit prefixChanged(m_prefix);
}

void Controller::setAddressDulication(QString addressDulication)
{
    if (m_addressDulication == addressDulication)
        return;

    m_addressDulication = addressDulication;
    emit addressDulicationChanged(m_addressDulication);
}

void Controller::setIsCheckAddressDulication(bool isCheckAddressDulication)
{
    if (m_isCheckAddressDulication == isCheckAddressDulication)
        return;

    m_isCheckAddressDulication = isCheckAddressDulication;
    emit isCheckAddressDulicationChanged(m_isCheckAddressDulication);
}

void Controller::setOutputText(QString outputText)
{
    if (m_outputText == outputText)
        return;

    m_outputText = outputText;
    emit outputTextChanged(m_outputText);
}

void Controller::setInputText(QString inputText)
{
    qDebug() << "setInputText asdf";
    if (m_inputText == inputText)
        return;

    m_inputText = inputText;
    emit inputTextChanged(m_inputText);
}

void Controller::setOutputText2(QString outputText2)
{
    if (m_outputText2 == outputText2)
        return;

    m_outputText2 = outputText2;
    emit outputText2Changed(m_outputText2);
}

void Controller::setOutputText3(QString outputText3)
{
    if (m_outputText3 == outputText3)
        return;

    m_outputText3 = outputText3;
    emit outputText3Changed(m_outputText3);
}

QString Controller::createOutputTextKEPserver(const QList<SptrRawData> &listData)
{
    QString resutl, temp;
    //qDebug() << "createOutputTextKEPserver " << listData.length();
    resutl = "Tag Name,Address,Data Type,Respect Data Type,Client Access,Scan Rate,Scaling,Raw Low,Raw High,Scaled Low,Scaled High,Scaled Data Type,Clamp Low,Clamp High,Eng Units,Description,Negate Value\n";
    foreach (SptrRawData data, listData) {
        temp = data->name + "," +
                WorkWithFile::getInstance()->convertAddressPlcToKEPserver(data->address, data->type) +
                "," +
                convertTypeForKEPServer(data->type) +
                ",1,R/W,100" + '\n';
        resutl += temp;
    }
    return resutl;
}

QString Controller::createOutputTextScadaAndKEPServer(const QList<SptrRawData> &listData)
{
    QString result, temp;
    foreach (SptrRawData data, listData) {
        temp = m_prefix + data->name + "," +
                Setting::getInstance()->getBrowserPathScada() + data->name +
                ",Always,,," +
                Setting::getInstance()->getNodeIdScada() + data->name + '\n';
        result += temp;
    }
    return result;
}

QString Controller::convertTypeForKEPServer(const QString &type)
{
    QString result;
    qDebug() << "convertTypeForKEPServer: " << type;
    QString data = type;
    if(data =="BOOL") {
        result = "Boolean";
    } else if(data =="INT") {
        result = "Short";
    } else if(data == "UINT") {
        result = "Word";
    } else if(data == "WORD") {
        result = "Word";
    } else if(data =="DINT") {
        result = "Long";
    } else if(data =="UDINT") {
        result = "Dword";
    } else if(data =="REAL") {
        result = "Float";
    } else if(data =="DWORD") {
        result = "Dword";
    } else {
        result = "Error convert type";
    }
    return result;
}

QList<SptrRawData> Controller::convertRawDataApplicationToRawData(const QList<SptrRawDataApplication> &listRawDataApplication)
{
    QList<SptrRawData> result;
    foreach (SptrRawDataApplication rawDataApplication, listRawDataApplication) {
        SptrRawData data = SptrRawData(new rawData());
        data->name = rawDataApplication->name;
        data->type = rawDataApplication->type;
        data->address = rawDataApplication->directAddress;
        result.append(data);
    }

    return result;
}

void Controller::setPath(QString path)
{
    if (m_path == path)
        return;

    m_path = path;
    emit pathChanged(m_path);
}

void Controller::setScanGroup(QString scanGroup)
{
    if (m_scanGroup == scanGroup)
        return;

    m_scanGroup = scanGroup;
    emit scanGroupChanged(m_scanGroup);
}

void Controller::setPathTxt(QString pathTxt)
{
    if (m_pathTxt == pathTxt)
        return;

    m_pathTxt = pathTxt;
    emit pathTxtChanged(m_pathTxt);

    QString pathFolderTxt = m_pathTxt;
    QStringList list = pathFolderTxt.split("/");
    pathFolderTxt.remove(list.last());
    setPathFolderTxt("file:///" + pathFolderTxt);
    //qInfo() << "Controller::setPathTxt: " << m_pathFolderTxt;
}

void Controller::setPathXml(QString pathXml)
{
    if (m_pathXml == pathXml)
        return;

    m_pathXml = pathXml;
    emit pathXmlChanged(m_pathXml);

    QString pathFolderXml= m_pathXml;
    QStringList list = pathFolderXml.split("/");
    pathFolderXml.remove(list.last());
    setPathFolderXml("file:///" + pathFolderXml);
    //qInfo() << "Controller::setPathTxt: " << m_pathFolderXml;
}

void Controller::setPathFolderTxt(QString pathFolderTxt)
{
    if (m_pathFolderTxt == pathFolderTxt)
        return;

    m_pathFolderTxt = pathFolderTxt;
    emit pathFolderTxtChanged(m_pathFolderTxt);
}

void Controller::setPathFolderXml(QString pathFolderXml)
{
    if (m_pathFolderXml == pathFolderXml)
        return;

    m_pathFolderXml = pathFolderXml;
    emit pathFolderXmlChanged(m_pathFolderXml);
}


