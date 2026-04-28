#include "include/WorkWithFile.h"
#include "include/controller/Controller.h"
#include <QFile>
#include <QDebug>
#include <iostream>
#include "include/common/FileFolder.h"
#include "include/controller/ControllerCommon.h"
#include "include/setting.h"
using namespace std;

WorkWithFile *WorkWithFile::m_instance = nullptr;
WorkWithFile::WorkWithFile()
    : m_pathDataInit("data/init.xml")
{
    //test();
    //QString path = R"(I:\15_Casla\98_Casla\17_CreateVariableDataSchneiderHMI\CreateVariableDataSchneiderHMI\doc\input\ThapLamMat-Line4-V01.MyController.Application.xml)";
    //readFileRawDataApp(path);
    init();
}

WorkWithFile::~WorkWithFile()
{
    if(m_instance != nullptr){
        delete m_instance;
        m_instance = nullptr;
    }
}

WorkWithFile *WorkWithFile::getInstance()
{
    if(m_instance == nullptr) {
        m_instance = new WorkWithFile();
    }
    return m_instance;
}

void WorkWithFile::test()
{
    qInfo() << "WorkWithFile::test()";
    //QString path = "I:\\15_Casla\\98_Casla\\17_CreateVariableDataSchneiderHMI\\doc\\global.txt";
    //QString path = R"(I:\15_Casla\98_Casla\17_CreateVariableDataSchneiderHMI\doc\global.txt)";
    QString path = R"(C:\Users\CTCT\Documents\09_CrreateVariableDataSchneiderHMI\doc\global.txt)";
    readFileRawData(path);
}

void WorkWithFile::init()
{
    FileFolder::createFolder("data");
    QFile mFile(m_pathDataInit);
    if(!QFile::exists(m_pathDataInit)) {
        if(mFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream stream(&mFile);
//            QString data = R"(
//                           <datainit>
//                               <pathFile>
//                                    <pathTxt path="a1"></pathTxt>
//                                    <pathXml path="a2"></pathXml>
//                               </pathFile>
//                           </datainit>
//                           )";
            QString currentPathTxt = QDir::currentPath() + "/global.txt";
            QString currentPathXML = QDir::currentPath() + "/global.xml";
            qInfo() << "WorkWithFile::init(): " << currentPathTxt + "-" + currentPathXML;
            QDomDocument mXML;
            QString instruction = R"(version="1.0" encoding="UTF-16")";
//            QDomProcessingInstruction declaration = mXML.createProcessingInstruction("xml",  "version=\"1.0\" encoding=\"UTF-16\"");
//            mXML.appendChild(declaration);
            QDomElement datainit = mXML.createElement("datainit");
            QDomElement pathFile = mXML.createElement("pathFile");
            QDomElement pathTxt = mXML.createElement("pathTxt");
            QDomElement pathXml = mXML.createElement("pathXml");
            pathTxt.setAttribute("path", currentPathTxt);
            pathXml.setAttribute("path", currentPathXML);
            pathFile.appendChild(pathTxt);
            pathFile.appendChild(pathXml);
            datainit.appendChild(pathFile);
            mXML.appendChild(datainit);


            stream << mXML;
            mFile.close();
        }
    }

    if(!mFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qInfo() << "WorkWithFile::init(): error open file";
        return;
    }
    QString dataString = mFile.readAll();
    mFile.close();

    QDomDocument mXML;
    if(!mXML.setContent(dataString)) {
        qInfo() << "WorkWithFile::init() Error set content";
        return;
    }
    QString pathTxt, pathXml;
    QDomElement rootElement = mXML.documentElement();
    QDomNodeList listPathFile = rootElement.elementsByTagName("pathFile");

    qInfo() << listPathFile.count();
    if(listPathFile.count() > 0) {
        QDomElement data = listPathFile.at(0).toElement();
        QDomNodeList listPathTxt = data.elementsByTagName("pathTxt");
        pathTxt = listPathTxt.at(0).toElement().attribute("path");

        QDomNodeList listPathXml = data.elementsByTagName("pathXml");
        pathXml = listPathXml.at(0).toElement().attribute("path");
    }

    qInfo() << pathTxt << "-" << pathXml;

    Controller::getInstance()->setPathTxt(pathTxt);
    Controller::getInstance()->setPathXml(pathXml);
}

QList<SptrRawData> WorkWithFile::readFileRawData(const QString &pathFile)
{
    QList<SptrRawData> listRawData;
    QFile mFile(pathFile);
    if(!mFile.open(QIODevice::ReadOnly | QIODevice::Text)){
        qInfo() << "WorkWithFile::readFileRawData: error";
        return listRawData;
    }

    QString data;
    QTextStream in(&mFile);

    while (!in.atEnd()) {
        SptrRawData mRawData = SptrRawData(new rawData());
        data = mFile.readLine();

        //qInfo() << "1: " << data;

        if(data.contains("//")) {       // remove after comments
            data.remove(data.indexOf("//"), data.length()-data.indexOf("//"));
        }


        //qInfo() << "2: " << data;

        data.replace("\t","");
        data.replace("\n","");
        data.replace(" ","");
        data.replace("AT%",":%");

        if(!data.contains("%"))
            continue;

        if(data.at(0) == "/" && data.at(1) == "/")      // comment
            continue;
        data = data.remove(data.indexOf(';'), data.length()-data.indexOf(';'));
        if(data.contains(":=")){
            data = data.remove(data.indexOf('=')-1, data.length()-data.indexOf(';')+1);     // from :=
        }

        QList<QString> listData = data.split(":");
        if(listData.size() > 3) {
            qInfo() << "Error: " << data;
            break;
        }
        mRawData->name = listData.at(0);

        QString address = listData.at(1);
        QString type = listData.at(2).toUpper();
        if(type.contains("ARRAY")) {
            type.replace("ARRAY", "T_ARRAY");
            type.replace("[", "__");
            type.replace("..", "__");
            type.replace(",", "__");
            type.replace("]", "__");
            type.replace("OF", "OF_");
            address = "%MB" + address.right(address.length()-3);
        }
        mRawData->address = address;
        mRawData->type = type;

        qInfo() << mRawData->name << "-" << mRawData->address << "-" << mRawData->type;
        //qInfo() << data;
        //cout << data.toStdString();
        listRawData.append(mRawData);
    }

//    for(auto &i : listRawData) {
//        qInfo() << i->name;
//    }

    //convertRawDataToStructData(listRawData);

    return listRawData;
}

QList<SptrRawData> WorkWithFile::readInputRawData(const QString &stringData)
{
    QList<SptrRawData> listRawData;
    //QString data;

    QList<QString> lineData = stringData.split('\n');
    qInfo() << "readInputRawData length: " << lineData.length();

    foreach (QString data, lineData) {
        SptrRawData mRawData = SptrRawData(new rawData());
        //qInfo() << "1: " << data;

        if(data.contains("//")) {       // remove after comments
            data.remove(data.indexOf("//"), data.length()-data.indexOf("//"));
        }


        //qInfo() << "2: " << data;

        data.replace("\t","");
        data.replace("\n","");
        data.replace(" ","");
        data.replace("AT%",":%");

        if(!data.contains("%"))
            continue;

        if(data.at(0) == "/" && data.at(1) == "/")      // comment
            continue;
        data = data.remove(data.indexOf(';'), data.length()-data.indexOf(';'));
        if(data.contains(":=")){
            data = data.remove(data.indexOf('=')-1, data.length()-data.indexOf(';')+1);     // from :=
        }

        QList<QString> listData = data.split(":");
        if(listData.size() > 3) {
            qInfo() << "Error: " << data;
            break;
        }
        mRawData->name = listData.at(0);

        QString address = listData.at(1);
        QString type = listData.at(2).toUpper();
        if(type.contains("ARRAY")) {
            type.replace("ARRAY", "T_ARRAY");
            type.replace("[", "__");
            type.replace("..", "__");
            type.replace(",", "__");
            type.replace("]", "__");
            type.replace("OF", "OF_");
            address = "%MB" + address.right(address.length()-3);
        }
        mRawData->address = address;
        mRawData->type = type;

        qInfo() << mRawData->name << "-" << mRawData->address << "-" << mRawData->type;
        //qInfo() << data;
        //cout << data.toStdString();
        listRawData.append(mRawData);
    }

    for(auto &i : listRawData) {
        qInfo() << i->name;
    }


    return listRawData;
}

QList<SptrVariableHMI> WorkWithFile:: convertRawDataToStructData(const QList<SptrRawData> &listRawData)
{
    QList<SptrVariableHMI> listVariable;

    if(listRawData.size() < 1) {
        qInfo() << "WorkWithFile::convertRawDataToStructData: error size list";
        return listVariable;
    }

    for (int i = 0; i < listRawData.size(); ++i) {
        SptrVariableHMI var = SptrVariableHMI(new variable());

        if(!(listRawData.at(i)->address.contains("MX") || listRawData.at(i)->address.contains("MW")
                || listRawData.at(i)->address.contains("MD") || listRawData.at(i)->address.contains("QX")
                || listRawData.at(i)->address.contains("MB"))) {
            continue;
        }
        if(!listRawData.at(i)->type.contains("T_ARRAY")) {
            var->var.name = listRawData.at(i)->name;
            var->var.type = listRawData.at(i)->type;
            var->Source = "External";
            var->Sharing = "None";
            var->LoggingGroup = "None";
            var->ScanGroup = Controller::getInstance()->scanGroup();    //"ModbusEquipment01";
            var->DeviceAddress = convertAddressPlcToHMI(listRawData.at(i)->type, listRawData.at(i)->address);
            var->LogUserOperations = "Disabled";
            listVariable.append(var);
        } else {
            QList<SptrVariableHMI> list = createVariableFromArray(listRawData.at(i));
            listVariable.append(list);
        }
    }

    return listVariable;
}

QList<SptrVariableHMI> WorkWithFile:: convertRawDataToStructData(const QList<SptrRawDataApplication> &listRawDataApplication)
{
    QList<SptrRawData> listRawData = convertSptrRawDataApplicationToSptrRawData(listRawDataApplication);
    return convertRawDataToStructData(listRawData);
}

QList<SptrTagScada> WorkWithFile::convertRawDataToScadaTagStructData(const QList<SptrRawData> &listVariable)
{
    QList<SptrTagScada> listScadaData;
    for (int i = 0; i < listVariable.length(); ++i) {
        SptrTagScada var = SptrTagScada(new scadaTag());
        var->name = Controller::getInstance()->prefix() + listVariable.at(i)->name;
        var->array = "0";
        var->type = convertTypePLCToScada(listVariable.at(i)->type);
        var->description = "";
        var->scope = "Server";
        var->UAExternal = "Disable";
        listScadaData.append(var);
    }
    return listScadaData;
}

QList<SptrTagScada> WorkWithFile::convertRawDataToScadaTagStructData(const QList<SptrVariableHMI> &listVariable)
{
    QList<SptrTagScada> listScadaData;
    for (int i = 0; i < listVariable.length(); ++i) {
        SptrTagScada var = SptrTagScada(new scadaTag());
        var->name = Controller::getInstance()->prefix() + listVariable.at(i)->var.name;
        var->array = "0";
        var->type = convertTypePLCToScada(listVariable.at(i)->var.type);
        var->description = "";
        var->scope = "Server";
        var->UAExternal = "Disable";
        listScadaData.append(var);
    }
    return listScadaData;
}

QList<SptrScadaAddress> WorkWithFile::convertRawDataToScadaAddressStructData(const QList<SptrVariableHMI> &listVariable)
{
    QList<SptrScadaAddress> listScadaData;
    for (int i = 0; i < listVariable.length(); ++i) {
        SptrScadaAddress var = SptrScadaAddress(new scadaAddress());
        var->name = Controller::getInstance()->prefix() + listVariable.at(i)->var.name;
        var->type = listVariable.at(i)->var.type;
        var->station = Controller::getInstance()->station();
        var->address = convertAddressHmiToScada(listVariable.at(i)->var.type, listVariable.at(i)->DeviceAddress);
        listScadaData.append(var);
    }
    return listScadaData;
}

QList<SptrScadaAddress> WorkWithFile::convertRawDataToScadaAddressStructData(const QList<SptrRawData> &listVariable)
{
    QList<SptrScadaAddress> listScadaData;
    for (int i = 0; i < listVariable.length(); ++i) {
        SptrScadaAddress var = SptrScadaAddress(new scadaAddress());
        var->name = Controller::getInstance()->prefix() + listVariable.at(i)->name;
        var->type = listVariable.at(i)->type;
        var->station = Controller::getInstance()->station();
        var->address = convertAddressPlcToScada(listVariable.at(i)->type, listVariable.at(i)->address);
        listScadaData.append(var);
    }
    return listScadaData;
}

bool WorkWithFile::checkDulicateAddress(const QList<SptrVariableHMI> &listVar, QString &addressDulication)
{
    bool result = false;
    for (int i = 0; i < listVar.length()-1; ++i) {
        for (int j = i+1; j < listVar.length(); ++j) {
            if(listVar.at(i)->DeviceAddress == listVar.at(j)->DeviceAddress) {
                addressDulication += listVar.at(i)->var.name + "-";
                addressDulication += listVar.at(i)->DeviceAddress + ", ";
                result = true;
            }
        }
    }
    addressDulication.remove(addressDulication.length()-2,2);
    return result;
}

bool WorkWithFile::checkDulicateAddress(const QList<SptrRawData> &listVar, QString &addressDulication)
{
    bool result = false;
    for (int i = 0; i < listVar.length()-1; ++i) {
        for (int j = i+1; j < listVar.length(); ++j) {
            if(listVar.at(i)->address == listVar.at(j)->address) {
                addressDulication += listVar.at(i)->name + "-";
                addressDulication += listVar.at(i)->address + ", ";
                result = true;
            }
        }
    }
    addressDulication.remove(addressDulication.length()-2,2);
    return result;
}


QList<SptrRawDataApplication> WorkWithFile::readFileRawDataXML(const QString &pathFile)
{
    qInfo() << "WorkWithFile::readFileRawDataXML " << pathFile;
    QList<SptrRawDataApplication> listRawDataApp;
    QFile mFile(pathFile);
    if(!mFile.open(QIODevice::ReadOnly)) {
        qInfo() << "WorkWithFile::readFileRawDataApp error open file";
    }
    QDomDocument mXML;
    QString content = mFile.readAll();
    mFile.close();

    if(!mXML.setContent(content)) {
        return listRawDataApp;
    }

    QDomElement rootElement = mXML.documentElement();
    QDomNodeList nodeList = rootElement.elementsByTagName("NodeList");
    qInfo() << "count of nodeList: " << nodeList.size();
    for (int i = 0; i < nodeList.size(); ++i) {
        QDomElement nodeListChild = nodeList.at(i).toElement();
        QDomNodeList listNodeApp = nodeListChild.elementsByTagName("Node");
        qInfo() << "count of listNodeApp: " << listNodeApp.size();
        for (int j = 0; j < listNodeApp.size(); ++j) {
            QDomElement nodeAppChild = listNodeApp.at(j).toElement();
            QString nameNodeApp = nodeAppChild.attribute("name");
            //qInfo() << "name node: " << nameNodeApp;        // Application and GLV or GLV_2 and ... child

            SptrRawDataApplication rawData = SptrRawDataApplication(new rawDataApplication());
            if(nodeAppChild.attribute("type") == "") {
                continue;
            }

            rawData->name = nodeAppChild.attribute("name");
            rawData->type = nodeAppChild.attribute("type");
            rawData->access = nodeAppChild.attribute("access");
            rawData->directAddress = nodeAppChild.attribute("directaddress");

            listRawDataApp.append(rawData);

            /*
            QDomNodeList listNodeApp2 = nodeAppChild.elementsByTagName("Node");
            for (int k = 0; k < listNodeApp2.size(); ++k) {
                QDomElement nodeApp2 = listNodeApp2.at(k).toElement();
                QString nameNodeApp2 = nodeApp2.attribute("name");  // GLV or GLV_2
                qInfo() << "nameNodeApp2: " << nameNodeApp2;

                QDomNodeList listNodeApp3 = nodeApp2.elementsByTagName("Node");
                for (int m = 0; m < listNodeApp3.size(); ++m) {
                    QDomElement nodeApp3 = listNodeApp3.at(m).toElement();

                    SptrRawDataApplication rawData = SptrRawDataApplication(new rawDataApplication());
                    rawData->name = nodeApp3.attribute("name");
                    rawData->type = nodeApp3.attribute("type");
                    rawData->access = nodeApp3.attribute("access");
                    rawData->directAddress = nodeApp3.attribute("directaddress");

                    listRawDataApp.append(rawData);
                }
            }*/
        }
    }

#ifdef ENABLE_COMMENT
    qInfo() << "-------------------------------------------------------";
    qInfo() << "count of listRawDataApp: " << listRawDataApp.count();
    for (int i = 0; i < listRawDataApp.size(); ++i) {
        qInfo() << "name: " << listRawDataApp.at(i)->name << "\t\t- type: " << listRawDataApp.at(i)->type
                << "\t\t- access: " << listRawDataApp.at(i)->access << "\t\t- directaddress: " << listRawDataApp.at(i)->directAddress;
    }
#endif
    return listRawDataApp;
}

bool WorkWithFile::savePath(QString pathTxt, QString pathXml)
{
    qInfo() << "WorkWithFile::savePath: " << pathTxt << "-" << pathXml;
    QDomDocument mXML;
    QFile mFile(m_pathDataInit);

    QDomElement datainit = mXML.createElement("datainit");
    QDomElement pathFile = mXML.createElement("pathFile");
    QDomElement txt = mXML.createElement("pathTxt");
    QDomElement xml = mXML.createElement("pathXml");
    txt.setAttribute("path", pathTxt);
    xml.setAttribute("path", pathXml);
    pathFile.appendChild(txt);
    pathFile.appendChild(xml);
    datainit.appendChild(pathFile);
    mXML.appendChild(datainit);

    if(!mFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qInfo() << "WorkWithFile::savePath: error open file";
        mFile.close();
        return false;
    }
    QTextStream stream(&mFile);
    stream << mXML;
    mFile.close();

    return true;
}

QString WorkWithFile::convertAddressPlcToHMI(const QString &type, const QString &address)
{
    // Type: BOOL, INT, UINT, DINT, UDINT, REAL
    // address: %MX10.0, %MW200, %MD400, %QX0.1
    QString result;
    QString add = address.toUpper();
    if(type.toUpper() == "BOOL") {
        QString addr = add.right(add.length()-add.indexOf('X')-1);
        QList<QString> list = addr.split('.');
        if(add.toUpper().contains("MX")) {
            result = "%MW" + QString::number(list.at(0).toInt()/2) + ":X" + QString::number(list.at(0).toInt()%2*8 + list.at(1).toInt());
        } else if(add.contains("QX")) {
            result = "%M" + QString::number(list.at(0).toInt()*8 + list.at(1).toInt());
        }
    } else if(type.toUpper() == "INT" || type.toUpper() == "UINT") {
        result =  add;
    } else if(type.toUpper() == "DINT" || type.toUpper() == "UDINT") {
        QString addr = add.right(add.length()-add.indexOf('D')-1);
        result = "%MD" + QString::number(addr.toInt()*2);
    } else if(type.toUpper() == "REAL") {
        QString addr;
        if(add.contains("MD")) {
            addr = add.right(add.length()-add.indexOf('D')-1);
        } else if(add.contains("MB")) {        // example %MB200
            addr = add.right(add.length()-add.indexOf('B')-1);
        } else {
            qInfo() << "WorkWithFile::convertAddress: error " << type;
        }
        result = "%MF" + QString::number(addr.toInt()*2);
    }

    //qInfo() << result;
    return result;
}

QString WorkWithFile::convertAddressPlcToKEPserver(const QString &address, const QString &dataType)
{   /* convert address from PLC to address KEP server

        Type PLC        PLC         KEPserver	Type KEP
        BOOL            %MX0.0      400001.0	Boolean
        BOOL            %MX12.3     400007.3	Boolean
        BOOL            %MX11.5     400006.13	Boolean
        INT             %MW0        400001      Short
        INT             %MW261      400262      Short
        UINT            %MW0        400001      Word
        UINT            %MW261      400262      Word
        DINT (2 word)	%MD0        400001      Long
        DINT (2 word)	%MD1        400003      Long
        UDINT (2 word)	%MD0        400001      Dword
        UDINT (2 word)	%MD1        400003      Dword
        Real (2 word)	%MD2        400005      Float
        Real (2 word)	%MD3        400007      Float
        BOOL (output Q) %QX0.0      000001      Boolean
        BOOL (output Q) %QX2.0      000017      Boolean
        BOOL (output Q) %QX2.1      000018      Boolean
    */
    QString result, addr = address.toUpper();
    QString data = dataType.toUpper();
    int offsetModbus = Setting::getInstance()->offsetModbus();
    qDebug() << "convertAddressKEPserver " << addr << "-" << data;

    if(data =="BOOL") {
        QString addNumber = addr.right(addr.length()-addr.indexOf('X')-1);
        QList<QString> list = addNumber.split('.');
        if(addr.contains("MX")) {
            result = QString::number(offsetModbus + list.at(0).toInt()/2) + "." + QString::number(list.at(0).toInt()%2*8 + list.at(1).toInt());
        } else if(addr.contains("QX")) {
            result = '0' + QString::number(1 + list.at(0).toInt()*8 + list.at(1).toInt());
        } else {
            result = "Error convert BOOL";
        }
    } else if(data =="INT" || data =="UINT" || data =="WORD" ) {
        int addNumber = addr.right(addr.length()-addr.indexOf("MW")-2).toInt();
        result = QString::number(offsetModbus + addNumber);
    } else if(data =="DINT" || data =="UDINT" || data =="REAL" || data =="DWORD") {
        int addNumber = addr.right(addr.length()-addr.indexOf("MD")-2).toInt();
        result = QString::number(offsetModbus + addNumber*2);
    } else {
        result = "Error convert address";
    }
    return result;
}

QString WorkWithFile::convertAddressHmiToScada(const QString &type, const QString &address)
{
    QString add = address;
    if(type == "BOOL") {
        add.replace(":X", ".");
        add.replace("X", "W");
    } else if(type == "DINT"  || type == "UDINT") {
        add.replace("MD", "MDW");
    } else {
        // don't changed;
    }
    return add;
}

QString WorkWithFile::convertAddressPlcToScada(const QString &dataType, const QString &address)
{
    /*
     *  Type                PLC         Scada expert
        BOOL                %MX0.0      %MW0.0
        BOOL                %MX12.3     %MW6.3
        BOOL                %MX11.5     %MW5.13
        INT                 %MW0        %MW0
        INT                 %MW261      %MW261
        UINT                %MW0        %MW0
        UINT                %MW261      %MW261
        DINT (2 word)       %MD0        %MDW0
        DINT (2 word)       %MD1        %MDW2
        UDINT (2 word)      %MD0        %MDW0
        UDINT (2 word)      %MD1        %MDW2
        Real (2 word)       %MD2        %MF4
        Real (2 word)       %MD3        %MF6
        "BOOL (output Q)"	%QX0.0      %M0
        "BOOL (output Q)"	%QX2.0      %M16
        "BOOL (output Q)"	%QX2.1      %M17
     */
    QString result;
    QString type = dataType.toUpper();
    QString add = address.toUpper();
    qDebug() << "convertAddressPlcToScada: " << dataType << "-" << address;
    if(type == "BOOL") {
        QString addr = add.right(add.length()-add.indexOf('X')-1);
        QList<QString> list = addr.split('.');
        if(add.contains("MX")) {
            result = "%MW" + QString::number(list.at(0).toInt()/2) + "." + QString::number(list.at(0).toInt()%2*8 + list.at(1).toInt());
        } else if(add.contains("QX")) {
            result = "%M" + QString::number(list.at(0).toInt()*8 + list.at(1).toInt());
        }
    } else if(type == "INT" || type == "UINT" || type == "WORD" ) {
        result =  add;
    } else if(type == "DINT" || type == "UDINT" || type == "DWORD") {
        QString addr = add.right(add.length()-add.indexOf('D')-1);
        result = "%MDW" + QString::number(addr.toInt()*2);
    } else if(type == "REAL") {
        QString addr;
        if(add.contains("MD")) {
            addr = add.right(add.length()-add.indexOf('D')-1);
        } else if(add.contains("MB")) {        // example %MB200
            addr = add.right(add.length()-add.indexOf('B')-1);
        } else {
            qInfo() << "WorkWithFile::convertAddressPlcToScada: error " << type;
        }
        result = "%MF" + QString::number(addr.toInt()*2);
    }

    //qInfo() << result;
    return result;

}

QString WorkWithFile::convertTypePLCToScada(const QString &dataType)
{
    QString result;
    QString type = dataType.toUpper();
    if(type =="BOOL") {
        result = "Boolean";
    } else if(type =="INT" || type =="UINT" || type =="WORD" || type =="DINT" || type =="UDINT" || type =="DWORD") {
         result = "Interger";
    } else if(type =="REAL") {
         result = "Real";
    } else if(type == "STRING") {
        result = "String";
    } else {
        result = "Error convertTypePLCToScada";
    }
    return result;
}

QList<QString> WorkWithFile::convertArrayAddress(const QString &type, const QString &address, const int count)
{
    QList<QString> result;
    // Type: INT, UINT, DINT, UDINT, REAL
    // Address: %MB10, %MB100, %MB1000, %MB115, %MB15
    if(!address.toUpper().contains("%MB")) {
        qInfo() << "WorkWithFile::convertArrayAddress";
        return result;
    }

    QString add = address.right(address.length()-3);
    for (int i = 0; i < count; ++i) {
        QString child;
        if(type.toUpper() == "INT" || type.toUpper() == "UINT") {
            child = "%MW" + QString::number(add.toInt()+i);
        } else if(type.toUpper() == "DINT" || type.toUpper() == "UDINT") {
            child = "%MD" + QString::number(add.toInt()*2+i*2);
        } else if(type.toUpper() == "REAL") {
            child = "%MF" + QString::number(add.toInt()*2+i*2);
        } else {
            break;
        }
        result.append(child);
    }

    return result;

}

void WorkWithFile::processNodeList(const QDomNodeList &nodeList) {
    qInfo() << "count of " << nodeList.size();
    for (int i = 0; i < nodeList.count(); ++i) {
        QDomElement node = nodeList.at(i).toElement();
        if (!node.isNull()) {
            QString nodeName = node.attribute("name");
            qDebug() << "Node name:" << nodeName;

            // Process child nodes if any
            QDomNodeList childNodes = node.elementsByTagName("Node");
            if (childNodes.count() > 0) {
                processNodeList(childNodes);
            }
        }
    }
}

void WorkWithFile::processDataInit(const QDomElement &dataInit) {
    QDomNodeList children = dataInit.childNodes();
    for (int i = 0; i < children.count(); ++i) {
        QDomNode node = children.at(i);
        if (node.isElement()) {
            QDomElement element = node.toElement();
            qDebug() << "Element name:" << element.tagName();

            // Process attributes if needed
            QDomNamedNodeMap attributes = element.attributes();
            for (int j = 0; j < attributes.count(); ++j) {
                QDomAttr attribute = attributes.item(j).toAttr();
                qDebug() << "Attribute:" << attribute.nodeName() << "Value:" << attribute.value();
            }
        }
    }
}

QList<SptrRawData> WorkWithFile::convertSptrRawDataApplicationToSptrRawData(QList<SptrRawDataApplication> listData)
{
    QList<SptrRawData> listDataRawData;
    if(listData.size() == 0) {
        qInfo() << "Error count of list = 0";
        return listDataRawData;
    }
    for (int i = 0; i < listData.size(); ++i) {
        SptrRawData data2 = SptrRawData(new rawData());
        data2->name = listData.at(i)->name;
        data2->type = convertType(listData.at(i)->type);
        data2->address = listData.at(i)->directAddress;
        listDataRawData.append(data2);
    }
    return listDataRawData;
}

QString WorkWithFile::convertType(QString type)
{
    /*
    <TypeSimple name="T_BIT_X_0" size="1" swapsize="0" typeclass="Bool" iecname="BIT" bitoffset="0" />
    <TypeSimple name="T_BIT_X_1" size="1" swapsize="0" typeclass="Bool" iecname="BIT" bitoffset="1" />
    <TypeSimple name="T_BIT_X_2" size="1" swapsize="0" typeclass="Bool" iecname="BIT" bitoffset="2" />
    <TypeSimple name="T_BIT_X_3" size="1" swapsize="0" typeclass="Bool" iecname="BIT" bitoffset="3" />
    <TypeSimple name="T_BIT_X_4" size="1" swapsize="0" typeclass="Bool" iecname="BIT" bitoffset="4" />
    <TypeSimple name="T_BIT_X_5" size="1" swapsize="0" typeclass="Bool" iecname="BIT" bitoffset="5" />
    <TypeSimple name="T_BIT_X_6" size="1" swapsize="0" typeclass="Bool" iecname="BIT" bitoffset="6" />
    <TypeSimple name="T_BIT_X_7" size="1" swapsize="0" typeclass="Bool" iecname="BIT" bitoffset="7" />
    <TypeSimple name="T_BOOL" size="1" swapsize="0" typeclass="Bool" iecname="BOOL" />
    <TypeSimple name="T_DINT" size="4" swapsize="4" typeclass="DInt" iecname="DINT" />
    <TypeSimple name="T_INT" size="2" swapsize="2" typeclass="Int" iecname="INT" />
    <TypeSimple name="T_REAL" size="4" swapsize="4" typeclass="Real" iecname="REAL" />
    <TypeSimple name="T_TIME" size="4" swapsize="4" typeclass="Time" iecname="TIME" />
    <TypeSimple name="T_UINT" size="2" swapsize="2" typeclass="UInt" iecname="UINT" />
    <TypeSimple name="T_WORD" size="2" swapsize="2" typeclass="Word" iecname="WORD" />
     */
    QString _BIT = "BIT";
    QString _INT = "T_INT";
    QString _UINT = "T_UINT";
    QString _DINT = "T_DINT";
    QString _UDINT = "T_UDINT";
    QString _REAL = "T_REAL";
    QString result = "";
    if(type.contains(_BIT)) {
        result = "BOOL";
    } else if(type == _INT) {
        result = "INT";
    } else if(type == _UINT) {
        result = "UINT";
    } else if(type == _DINT) {
        result = "DINT";
    } else if(type == _UDINT) {
        result = "UDINT";
    } else if(type == _REAL) {
        result = "REAL";
    } else if(type.contains("T_ARRAY")) {
        result = type;
    } else {
        qInfo() << "Error Controller::convertType " << type;
    }
    return result;
}

QList<SptrVariableHMI> WorkWithFile::createVariableFromArray(SptrRawData data)
{
    /*
     * <Node name="arr" type="T_ARRAY__1__5__OF_INT" access="ReadWrite" directaddress="%MB10" />
        <Node name="arr2" type="T_ARRAY__1__5__1__10__OF_INT" access="ReadWrite" directaddress="%MB800" />
        <Node name="arr3" type="T_ARRAY__1__5__1__10__0__9__OF_INT" access="ReadWrite" directaddress="%MB1000" />
        <Node name="arrDint" type="T_ARRAY__1__10__OF_DINT" access="ReadWrite" directaddress="%MB100" />
        <Node name="arrReal" type="T_ARRAY__1__10__OF_REAL" access="ReadWrite" directaddress="%MB115" />
        <Node name="arrUDint" type="T_ARRAY__1__5__OF_UDINT" access="ReadWrite" directaddress="%MB110" />
        <Node name="arrUint" type="T_ARRAY__1__10__OF_UINT" access="ReadWrite" directaddress="%MB20" />
     */
    QList<SptrVariableHMI> listVar;
    QList<QString> list = data->type.split("__");
    int count = (list.count()-2)/2;
    QList<QString> findType = data->type.split("_");

    if(count<1) return listVar;
    //point mPoint[count];

    //qInfo() << "WorkWithFile::createVariableFromArray 1";
    point *mPoint = new point[count];

    int maxCount = 0;

    for (int i = 0; i < count; ++i) {
        mPoint[i].begin = list.at(i*2+1).toInt();
        mPoint[i].end   = list.at(i*2+2).toInt();
        mPoint[i].current = mPoint[i].begin;
        if(maxCount == 0) {
            maxCount = mPoint[i].end-mPoint[i].begin+1;
        } else {
            maxCount *= (mPoint[i].end-mPoint[i].begin+1);
        }
        //qInfo() << "WorkWithFile::createVariableFromArray 2: " << maxCount;
    }
    qInfo() << "WorkWithFile::createVariableFromArray 3: type: " <<  data->type << "-maxCount: " << maxCount;
    QList<QString> listAddress = convertArrayAddress(findType.last(), data->address, maxCount);
    for (int i = 0; i < listAddress.count(); ++i) {
        qInfo() << data->name << ": " << listAddress.at(i);
    }


    //qInfo() << "WorkWithFile::createVariableFromArray: list count" << listAddress.count();
    int j = -1;
    do {
        ++j;
        //qInfo() << "WorkWithFile::createVariableFromArray 4 j: " << j;
        SptrVariableHMI var = SptrVariableHMI(new variable());
        var->var.name = data->name + "_" + ControllerCommon::generate(mPoint, count);
        var->var.type = findType.last();
        var->Source = "External";
        var->Sharing = "None";
        var->LoggingGroup = "None";
        var->ScanGroup = Controller::getInstance()->scanGroup();    //"ModbusEquipment01";
        //qInfo() << "WorkWithFile::createVariableFromArray 5 : " << listAddress.count();
        var->DeviceAddress = listAddress.at(j);
        var->LogUserOperations = "Disabled";
        //qInfo() << "WorkWithFile::createVariableFromArray 6 : ";
        listVar.append(var);
    } while (ControllerCommon::increamentMember(mPoint, count));

    delete [] mPoint;
    mPoint = nullptr;

    return  listVar;
}
