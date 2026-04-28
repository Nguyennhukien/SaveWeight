#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include "include/AppEngine.h"
#include <QIcon>

int main(int argc, char *argv[])
{
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);

    QGuiApplication app(argc, argv);

    //app.setWindowIcon(QIcon(":/image/NNK.png"));
    QQmlApplicationEngine engine;

    AppEngine::getInstance()->initialize(&engine);

    engine.load(QUrl(QStringLiteral("qrc:/qml/main.qml")));
    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
