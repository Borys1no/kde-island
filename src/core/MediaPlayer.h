
#ifndef MEDIAPLAYER_H
#define MEDIAPLAYER_H

#include <QObject>
#include <QString>
#include <QTimer>
#include <QUrl>

class MediaPlayer : public QObject {
  Q_OBJECT

  Q_PROPERTY(
      bool playerAvailable READ playerAvailable NOTIFY playerAvailableChanged)
  Q_PROPERTY(QString title READ title NOTIFY metadataChanged)
  Q_PROPERTY(QString artist READ artist NOTIFY metadataChanged)
  Q_PROPERTY(
      QString playbackStatus READ playbackStatus NOTIFY playbackStatusChanged)
  Q_PROPERTY(QUrl artUrl READ artUrl NOTIFY metadataChanged)

public:
  explicit MediaPlayer(QObject *parent = nullptr);

  bool playerAvailable() const;
  QString title() const;
  QString artist() const;
  QString playbackStatus() const;
  QUrl artUrl() const;

public slots:
  void playPause();
  void next();
  void previous();

signals:
  void playerAvailableChanged();
  void metadataChanged();
  void playbackStatusChanged();

private:
  void refresh();
  bool readPlayerData(const QString &service, QString &status, QString &title,
                      QString &artist, QUrl &artUrl) const;

  void executePlayerCommand(const QString &method);

  QString m_service;
  QString m_title;
  QString m_artist;
  QString m_playbackStatus;
  QUrl m_artUrl;
  bool m_playerAvailable = false;

  QTimer m_refreshTimer;
};

#endif // MEDIAPLAYER_H
