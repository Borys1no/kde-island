#include "NotificationReceiver.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDebug>

NotificationReceiver::NotificationReceiver(QObject *parent) : QObject(parent) {}

NotificationReceiver::~NotificationReceiver() { unregisterWatcher(); }

bool NotificationReceiver::registerWatcher() {
  if (m_registered) {
    return true;
  }

  QDBusConnection bus = QDBusConnection::sessionBus();

  if (!bus.isConnected()) {
    qWarning() << "NotificationReceiver: D-Bus session bus no conectada.";
    return false;
  }

  if (!bus.registerObject(QStringLiteral("/NotificationWatcher"),
                          QStringLiteral("org.kde.NotificationWatcher"), this,
                          QDBusConnection::ExportAllSlots |
                              QDBusConnection::ExportAllSignals)) {
    qWarning()
        << "NotificationReceiver: no se pudo exportar /NotificationWatcher:"
        << bus.lastError().message();
    return false;
  }

  QDBusMessage message = QDBusMessage::createMethodCall(
      QStringLiteral("org.freedesktop.Notifications"),
      QStringLiteral("/org/freedesktop/Notifications"),
      QStringLiteral("org.kde.NotificationManager"),
      QStringLiteral("RegisterWatcher"));

  // NoBlock: igual que libnotificationmanager; evita bloqueo antes del event
  // loop.
  bus.call(message, QDBus::NoBlock);

  m_registered = true;
  qInfo() << "NotificationReceiver: watcher registrado "
             "(org.kde.NotificationWatcher).";
  return true;
}

void NotificationReceiver::unregisterWatcher() {
  if (!m_registered) {
    return;
  }

  QDBusConnection bus = QDBusConnection::sessionBus();
  if (bus.isConnected()) {
    QDBusMessage message = QDBusMessage::createMethodCall(
        QStringLiteral("org.freedesktop.Notifications"),
        QStringLiteral("/org/freedesktop/Notifications"),
        QStringLiteral("org.kde.NotificationManager"),
        QStringLiteral("UnRegisterWatcher"));
    bus.call(message, QDBus::NoBlock);
  }

  bus.unregisterObject(QStringLiteral("/NotificationWatcher"));
  m_registered = false;
  qInfo() << "NotificationReceiver: watcher desregistrado.";
}

void NotificationReceiver::Notify(uint id, const QString &appName,
                                  uint replacesId, const QString &appIcon,
                                  const QString &summary, const QString &body,
                                  const QStringList &actions,
                                  const QVariantMap &hints, int timeout) {
  Q_UNUSED(id);
  Q_UNUSED(replacesId);
  Q_UNUSED(appIcon);
  Q_UNUSED(actions);
  Q_UNUSED(hints);
  Q_UNUSED(timeout);

  qInfo() << "NotificationReceiver: notificación recibida de" << appName << ":"
          << summary << "-" << body;

  emit notificationReceived(appName, summary, body);
}

void NotificationReceiver::CloseNotification(uint id) {
  qInfo() << "NotificationReceiver: notificación cerrada:" << id;
  emit notificationClosed(id);
}
