#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QIcon>

#include "weather.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setWindowIcon(QIcon(":/Images/scent edu-04.png"));

    qmlRegisterType<Weather>("io.vortan.weather",1,0,"Weather");
    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("Machine_control", "Main");

    return QCoreApplication::exec();
}
