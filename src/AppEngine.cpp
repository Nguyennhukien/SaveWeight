#include "include/AppEngine.h"
#include <QQmlContext>
AppEngine *AppEngine::m_instance = nullptr;
AppEngine::AppEngine(QObject *parent)
    : QObject (parent)
{

}

AppEngine::~AppEngine()
{
    if(m_instance != nullptr){
        delete m_instance;
        m_instance = nullptr;
    }
}

AppEngine *AppEngine::getInstance()
{
    if(m_instance == nullptr) {
        m_instance = new AppEngine();
    }
    return m_instance;
}

void AppEngine::initialize(QQmlApplicationEngine *engine)
{
    qInfo() << "AppEngine::initialize";
    //XML::getInstance()->test();
    registerType();
    setContextProperty(engine);
    WorkWithFile::getInstance();
}

void AppEngine::setContextProperty(QQmlApplicationEngine *engine)
{
    engine->rootContext()->setContextProperty("Controller", Controller::getInstance());
    engine->rootContext()->setContextProperty("ControllerConvertAddress", ControllerConvertAddress::getInstance());
    engine->rootContext()->setContextProperty("Setting", Setting::getInstance());
}

void AppEngine::registerType()
{
    qmlRegisterType<AppEnum>("AppEnums", 1, 0, "AppEnum");
}
