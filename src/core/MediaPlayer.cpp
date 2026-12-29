
#include "MediaPlayer.h"

#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusInterface>
#include <QDBusReply>
#include <QFile>
#include <QFileInfo>
#include <QStringList>
#include <QVariantMap>

namespace {
const QString mprisPrefix = QStringLiteral("org.mpris.MediaPlayer2.");
const QString playerPath = QStringLiteral("/org/mpris/MediaPlayer2");
const QString playerInterface = QStringLiteral("org.mpris.MediaPlayer2.Player");
const QString propertiesInterface =
    QStringLiteral("org.freedesktop.DBus.Properties");

struct PlayerData {
  QString service;
  QString status;
  QString title;
  QString artist;
  QUrl artUrl;
};

// En GetAll los tipos compuestos dentro de a{sv} llegan como QDBusArgument.
QVariantMap decodeMap(const QVariant &value) {
  if (value.userType() == qMetaTypeId<QDBusArgument>()) {
    QDBusArgument arg = value.value<QDBusArgument>();
    if (arg.currentType() == QDBusArgument::MapType) {
      QVariantMap map;
      arg >> map;
      return map;
    }
    return {};
  }
  return value.toMap();
}

QString decodeArtists(const QVariant &value) {
  if (value.userType() == qMetaTypeId<QDBusArgument>()) {
    QDBusArgument arg = value.value<QDBusArgument>();
    if (arg.currentType() == QDBusArgument::ArrayType) {
      QStringList list;
      arg >> list;
      return list.join(QStringLiteral(", "));
    }
    return QString();
  }
  if (value.canConvert<QStringList>()) {
    return value.toStringList().join(QStringLiteral(", "));
  }
  return value.toString();
}

// Snap/Flatpak escriben la portada en su /tmp privado.
// Se alcanza a través de /proc/<pid>/root.
QUrl resolveArtUrl(const QString &service, const QUrl &artUrl) {
  if (!artUrl.isLocalFile() || QFileInfo::exists(artUrl.toLocalFile())) {
    return artUrl;
  }

  QDBusConnectionInterface *busInterface =
      QDBusConnection::sessionBus().interface();
  if (!busInterface) {
    return artUrl;
  }

  const QDBusReply<uint> pidReply = busInterface->servicePid(service);
  if (!pidReply.isValid() || pidReply.value() == 0) {
    return artUrl;
  }

  const QString namespacePath = QStringLiteral("/proc/%1/root%2")
                                    .arg(pidReply.value())
                                    .arg(artUrl.toLocalFile());
  QFile file(namespacePath);
  if (file.open(QIODevice::ReadOnly)) {
    return QUrl::fromLocalFile(namespacePath);
  }

  return artUrl;
}
} // namespace

MediaPlayer::MediaPlayer(QObject *parent) : QObject(parent) {
  connect(&m_refreshTimer, &QTimer::timeout, this, &MediaPlayer::refresh);

  m_refreshTimer.setInterval(2000);

  refresh();
  m_refreshTimer.start();
}

bool MediaPlayer::playerAvailable() const { return m_playerAvailable; }

QString MediaPlayer::title() const { return m_title; }

QString MediaPlayer::artist() const { return m_artist; }

QString MediaPlayer::playbackStatus() const { return m_playbackStatus; }

QUrl MediaPlayer::artUrl() const { return m_artUrl; }

bool MediaPlayer::readPlayerData(const QString &service, QString &status,
                                 QString &title, QString &artist,
                                 QUrl &artUrl) const {
  QDBusConnection bus = QDBusConnection::sessionBus();

  QDBusInterface properties(service, playerPath, propertiesInterface, bus);

  if (!properties.isValid()) {
    return false;
  }

  QDBusReply<QVariantMap> reply = properties.call("GetAll", playerInterface);

  if (!reply.isValid()) {
    return false;
  }

  const QVariantMap playerData = reply.value();
  const QVariantMap metadata =
      decodeMap(playerData.value(QStringLiteral("Metadata")));

  status = playerData.value(QStringLiteral("PlaybackStatus")).toString();
  title = metadata.value(QStringLiteral("xesam:title")).toString();
  artist = decodeArtists(metadata.value(QStringLiteral("xesam:artist")));
  artUrl = resolveArtUrl(
      service, QUrl(metadata.value(QStringLiteral("mpris:artUrl")).toString()));

  return true;
}

void MediaPlayer::refresh() {
  QDBusConnection bus = QDBusConnection::sessionBus();

  if (!bus.isConnected()) {
    return;
  }

  QDBusConnectionInterface *busInterface = bus.interface();

  if (!busInterface) {
    return;
  }

  QDBusReply<QStringList> namesReply = busInterface->registeredServiceNames();

  if (!namesReply.isValid()) {
    return;
  }

  PlayerData fallback;
  PlayerData playing;
  bool hasFallback = false;
  bool hasPlaying = false;

  // Buscar reproductores compatibles con MPRIS.
  for (const QString &service : namesReply.value()) {
    if (!service.startsWith(mprisPrefix)) {
      continue;
    }

    PlayerData candidate;
    candidate.service = service;

    if (!readPlayerData(service, candidate.status, candidate.title,
                        candidate.artist, candidate.artUrl)) {
      continue;
    }

    // Priorizar Playing y mantener estable el reproductor ya seleccionado.
    if (candidate.status == QLatin1String("Playing")) {
      if (!hasPlaying || service == m_service) {
        playing = candidate;
        hasPlaying = true;
      }
      if (service == m_service) {
        break;
      }
    } else if (!hasFallback || service == m_service) {
      fallback = candidate;
      hasFallback = true;
    }
  }

  const bool available = hasPlaying || hasFallback;

  if (m_playerAvailable != available) {
    m_playerAvailable = available;
    emit playerAvailableChanged();
  }

  if (!available) {
    m_service.clear();

    const bool hadMetadata =
        !m_title.isEmpty() || !m_artist.isEmpty() || !m_artUrl.isEmpty();

    m_title.clear();
    m_artist.clear();
    m_artUrl.clear();

    if (!m_playbackStatus.isEmpty()) {
      m_playbackStatus.clear();
      emit playbackStatusChanged();
    }

    if (hadMetadata) {
      emit metadataChanged();
    }

    return;
  }

  const PlayerData selected = hasPlaying ? playing : fallback;
  m_service = selected.service;

  const bool metadataChanged = m_title != selected.title ||
                               m_artist != selected.artist ||
                               m_artUrl != selected.artUrl;

  if (metadataChanged) {
    m_title = selected.title;
    m_artist = selected.artist;
    m_artUrl = selected.artUrl;
    emit this->metadataChanged();
  }

  if (m_playbackStatus != selected.status) {
    m_playbackStatus = selected.status;
    emit playbackStatusChanged();
  }
}

void MediaPlayer::executePlayerCommand(const QString &method) {
  if (!m_playerAvailable || m_service.isEmpty()) {
    return;
  }

  QDBusInterface player(m_service, playerPath, playerInterface,
                        QDBusConnection::sessionBus());

  if (player.isValid()) {
    player.call(method);
  }

  refresh();
}

void MediaPlayer::playPause() {
  executePlayerCommand(QStringLiteral("PlayPause"));
}

void MediaPlayer::next() { executePlayerCommand(QStringLiteral("Next")); }

void MediaPlayer::previous() {
  executePlayerCommand(QStringLiteral("Previous"));
}
