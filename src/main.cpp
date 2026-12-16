
#include <QCoreApplication>
#include <QDebug>
#include <QGuiApplication>
#include <QObject>
#include <QQmlApplicationEngine>

#include "core/WindowState.h"

#include <QQmlContext>

int main(int argc, char *argv[]) {
  QGuiApplication app(argc, argv);

  // Estado de las ventanas e integración D-Bus
  WindowState windowState;

  if (!windowState.registerDBus()) {
    qWarning() << "No se pudo registrar el servicio D-Bus de KDE Island";
  } else {
    qDebug() << "Servicio D-Bus de KDE Island registrado correctamente";
  }

  QQmlApplicationEngine engine;
  engine.rootContext()->setContextProperty("windowState", &windowState);

  QObject::connect(
      &engine, &QQmlApplicationEngine::objectCreationFailed, &app,
      []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);

  engine.loadFromModule("KdeIsland", "Main");

  return app.exec();
}
