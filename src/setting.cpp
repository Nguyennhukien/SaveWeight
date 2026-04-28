#include "include/setting.h"
Setting *Setting::m_instance = nullptr;
Setting::Setting(QObject *parent) : QObject(parent)
  , m_offsetModbus(400001)
  , m_pathKepServer("NapLieu/Device1/GVL")
  , m_browserPathScada("/0:Objects/2:")
  , m_nodeIdScada("ns=2;s=")
{

}

Setting::~Setting()
{
    if(m_instance != nullptr){
        delete m_instance;
        m_instance = nullptr;
    }
}

Setting *Setting::getInstance()
{
    if(m_instance == nullptr) {
        m_instance = new Setting();
    }
    return m_instance;
}

QString Setting::pathKepServer() const
{
    return m_pathKepServer;
}

int Setting::offsetModbus() const
{
    return m_offsetModbus;
}

void Setting::setOffsetModbus(int offsetModbus)
{
    if (m_offsetModbus == offsetModbus)
        return;

    m_offsetModbus = offsetModbus;
    emit offsetModbusChanged(m_offsetModbus);
}

void Setting::setPathKepServer(QString pathKepServer)
{
    if (m_pathKepServer == pathKepServer)
        return;

    m_pathKepServer = pathKepServer;
    emit pathKepServerChanged(m_pathKepServer);

    QList<QString> listFolder = pathKepServer.split('/');
    m_browserPathScada = "/0:Objects/2:";
    m_nodeIdScada = "ns=2;s=";
    for (int i = 0; i < listFolder.length(); ++i) {
        m_browserPathScada += listFolder.at(i) + "/2:";
        m_nodeIdScada += listFolder.at(i) + ".";
    }
}

QString Setting::getNodeIdScada() const
{
    return m_nodeIdScada;
}

QString Setting::getBrowserPathScada() const
{
    return m_browserPathScada;
}


