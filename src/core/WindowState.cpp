
#include "WindowState.h"
#include <QDBusError>
#include <QDebug>

WindowState::WindowState(QObject *parent) : QObject(parent) {}

bool WindowState::blocked() const { return m_blocked; }

void WindowState::setBlocked(bool blocked) {
  if (m_blocked == blocked) {
    return;
  }

  m_blocked = blocked;
  emit blockedChanged();
}

bool WindowState::registerDBus() {
  QDBusConnection bus = QDBusConnection::sessionBus();

  if (!bus.isConnected()) {
    return false;
  }

  if (!bus.registerService("org.kde.KdeIsland")) {
    qWarning() << "Error registrando servicio D-Bus:" << bus.lastError().name()
               << bus.lastError().message();
    return false;
  }

  if (!bus.registerObject("/KdeIsland", this,
                          QDBusConnection::ExportAllSlots |
                              QDBusConnection::ExportAllProperties)) {
    qWarning() << "Error registrando objeto D-Bus:" << bus.lastError().name()
               << bus.lastError().message();

    bus.unregisterService("org.kde.KdeIsland");
    return false;
  }

  return true;
}