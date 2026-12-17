#pragma once

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantMap>

class NotificationReceiver : public QObject {
  Q_OBJECT
  Q_CLASSINFO("D-Bus Interface", "org.kde.NotificationWatcher")

public:
  explicit NotificationReceiver(QObject *parent = nullptr);
  ~NotificationReceiver() override;

  bool registerWatcher();
  void unregisterWatcher();

public slots:
  void Notify(uint id, const QString &appName, uint replacesId,
              const QString &appIcon, const QString &summary,
              const QString &body, const QStringList &actions,
              const QVariantMap &hints, int timeout);

  void CloseNotification(uint id);

signals:
  void notificationReceived(const QString &appName, const QString &summary,
                            const QString &body);
  void notificationClosed(uint id);

private:
  bool m_registered = false;
};
