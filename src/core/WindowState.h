
#pragma once

#include <QDBusConnection>
#include <QObject>

class WindowState : public QObject {
  Q_OBJECT

  Q_CLASSINFO("D-Bus Interface", "org.kde.KdeIsland")

  Q_PROPERTY(bool blocked READ blocked NOTIFY blockedChanged)

public:
  explicit WindowState(QObject *parent = nullptr);

  bool blocked() const;

  bool registerDBus();

public slots:
  void setBlocked(bool blocked);

signals:
  void blockedChanged();

private:
  bool m_blocked = false;
};
