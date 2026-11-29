#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include "game/GameController.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    GameController gameController;

    QQmlApplicationEngine engine;
    engine.setInitialProperties({{"gameController", QVariant::fromValue(&gameController)}});
    engine.loadFromModule("AntWar", "Main");

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
