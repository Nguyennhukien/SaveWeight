#ifndef ENGINE_H
#define ENGINE_H

#include <QObject>
#include <QQmlApplicationEngine>
#include "include/XML.h"
#include "include/controller/Controller.h"
#include "include/WorkWithFile.h"
#include "include/controller/controllerconvertaddress.h"
#include "include/common/appenum.h"
#include "include/setting.h"

class AppEngine : public QObject
{
    Q_OBJECT
public:
    AppEngine(QObject *parent = nullptr);
    ~AppEngine();

    static AppEngine *getInstance();
    void initialize(QQmlApplicationEngine *engine);
    void setContextProperty(QQmlApplicationEngine *engine);
    void registerType();

private:
    static AppEngine *m_instance;

};

#endif
