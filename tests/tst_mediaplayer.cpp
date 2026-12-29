#include "../src/core/MediaPlayer.h"

#include <QDBusConnection>
#include <QSignalSpy>
#include <QStringList>
#include <QTemporaryFile>
#include <QThread>
#include <QUrl>
#include <QVariantMap>
#include <QtTest>
#include <memory>

class FakeMprisObject : public QObject {
  Q_OBJECT
  Q_CLASSINFO("D-Bus Interface", "org.mpris.MediaPlayer2.Player")
  Q_PROPERTY(QString PlaybackStatus READ playbackStatus WRITE setPlaybackStatus
                 NOTIFY playbackStatusChanged)
  Q_PROPERTY(QVariantMap Metadata READ metadata WRITE setMetadata NOTIFY
                 metadataChanged)

public:
  explicit FakeMprisObject(const QString &serviceName)
      : m_serviceName(serviceName),
        m_connectionName(QString(serviceName).replace(QLatin1Char('.'),
                                                     QLatin1Char('_'))) {}

  QString playbackStatus() const { return m_playbackStatus; }
  void setPlaybackStatus(const QString &status) { m_playbackStatus = status; }

  QVariantMap metadata() const { return m_metadata; }
  void setMetadata(const QVariantMap &metadata) { m_metadata = metadata; }

  bool registerOnBus() {
    QDBusConnection bus =
        QDBusConnection::connectToBus(QDBusConnection::SessionBus,
                                      m_connectionName);
    return bus.isConnected() &&
           bus.registerObject(
               QStringLiteral("/org/mpris/MediaPlayer2"), this,
               QDBusConnection::ExportAllProperties |
                   QDBusConnection::ExportAllSlots) &&
           bus.registerService(m_serviceName);
  }

  void unregisterFromBus() {
    {
      QDBusConnection bus =
          QDBusConnection::connectToBus(QDBusConnection::SessionBus,
                                        m_connectionName);
      bus.unregisterService(m_serviceName);
      bus.unregisterObject(QStringLiteral("/org/mpris/MediaPlayer2"));
    }
    QDBusConnection::disconnectFromBus(m_connectionName);
  }

  int playPauseCount = 0;
  int nextCount = 0;
  int previousCount = 0;

public slots:
  void PlayPause() {
    ++playPauseCount;
    m_playbackStatus = m_playbackStatus == QLatin1String("Playing")
                           ? QStringLiteral("Paused")
                           : QStringLiteral("Playing");
  }
  void Next() { ++nextCount; }
  void Previous() { ++previousCount; }

signals:
  void playbackStatusChanged();
  void metadataChanged();

private:
  QString m_serviceName;
  QString m_connectionName;
  QString m_playbackStatus = QStringLiteral("Stopped");
  QVariantMap m_metadata;
};

class FakeMprisPlayer {
public:
  explicit FakeMprisPlayer(const QString &serviceName)
      : m_object(new FakeMprisObject(serviceName)) {
    m_object->moveToThread(&m_thread);
    m_thread.start();
    m_registered = runInThread([this]() { return m_object->registerOnBus(); });
  }

  ~FakeMprisPlayer() {
    runInThread([this]() { m_object->unregisterFromBus(); });
    m_thread.quit();
    m_thread.wait();
    delete m_object;
  }

  bool isRegistered() const { return m_registered; }

  void setPlaybackStatus(const QString &status) {
    runInThread([this, status]() { m_object->setPlaybackStatus(status); });
  }

  void setMetadata(const QVariantMap &metadata) {
    runInThread([this, metadata]() { m_object->setMetadata(metadata); });
  }

  int playPauseCount() {
    return runInThread([this]() { return m_object->playPauseCount; });
  }

  int nextCount() {
    return runInThread([this]() { return m_object->nextCount; });
  }

  int previousCount() {
    return runInThread([this]() { return m_object->previousCount; });
  }

private:
  template <typename F>
  auto runInThread(F fn) -> std::invoke_result_t<F> {
    using R = std::invoke_result_t<F>;
    if constexpr (std::is_void_v<R>) {
      QMetaObject::invokeMethod(m_object, fn, Qt::BlockingQueuedConnection);
    } else {
      R result{};
      QMetaObject::invokeMethod(m_object, [&]() { result = fn(); },
                                Qt::BlockingQueuedConnection);
      return result;
    }
  }

  QThread m_thread;
  FakeMprisObject *m_object;
  bool m_registered = false;
};

class TestMediaPlayer : public QObject {
  Q_OBJECT

private slots:
  void sinReproductoresNoEstaDisponible() {
    MediaPlayer player;

    QCOMPARE(player.playerAvailable(), false);
    QVERIFY(player.title().isEmpty());
    QVERIFY(player.artist().isEmpty());
    QVERIFY(player.artUrl().isEmpty());
  }

  void leeMetadatosYEstadoMpris() {
    FakeMprisPlayer fake(QStringLiteral("org.mpris.MediaPlayer2.testMeta"));
    QVERIFY(fake.isRegistered());
    fake.setPlaybackStatus(QStringLiteral("Playing"));
    fake.setMetadata(QVariantMap{
        {QStringLiteral("xesam:title"), QStringLiteral("Título ñandú")},
        {QStringLiteral("xesam:artist"),
         QStringList{QStringLiteral("Artista Uno"), QStringLiteral("Artista Dos")}},
        {QStringLiteral("mpris:artUrl"),
         QStringLiteral("file:///tmp/portada.png")}});

    MediaPlayer player;

    QCOMPARE(player.playerAvailable(), true);
    QCOMPARE(player.playbackStatus(), QStringLiteral("Playing"));
    QCOMPARE(player.title(), QStringLiteral("Título ñandú"));
    QCOMPARE(player.artist(), QStringLiteral("Artista Uno, Artista Dos"));
    QCOMPARE(player.artUrl(), QUrl(QStringLiteral("file:///tmp/portada.png")));
  }

  void aceptaArtistaComoTextoSimple() {
    FakeMprisPlayer fake(QStringLiteral("org.mpris.MediaPlayer2.testArtistStr"));
    QVERIFY(fake.isRegistered());
    fake.setPlaybackStatus(QStringLiteral("Paused"));
    fake.setMetadata(QVariantMap{
        {QStringLiteral("xesam:title"), QStringLiteral("Canción")},
        {QStringLiteral("xesam:artist"), QStringLiteral("Solista")}});

    MediaPlayer player;

    QCOMPARE(player.artist(), QStringLiteral("Solista"));
    QCOMPARE(player.title(), QStringLiteral("Canción"));
  }

  void conservaArtUrlAccesibleSinReescribir() {
    QTemporaryFile cover;
    QVERIFY(cover.open());

    FakeMprisPlayer localFake(QStringLiteral("org.mpris.MediaPlayer2.testLocalArt"));
    FakeMprisPlayer remoteFake(QStringLiteral("org.mpris.MediaPlayer2.testRemoteArt"));
    FakeMprisPlayer missingFake(QStringLiteral("org.mpris.MediaPlayer2.testMissingArt"));
    QVERIFY(localFake.isRegistered());
    QVERIFY(remoteFake.isRegistered());
    QVERIFY(missingFake.isRegistered());

    const QUrl localArt = QUrl::fromLocalFile(cover.fileName());
    localFake.setPlaybackStatus(QStringLiteral("Paused"));
    localFake.setMetadata(QVariantMap{
        {QStringLiteral("mpris:artUrl"), localArt.toString()}});

    remoteFake.setPlaybackStatus(QStringLiteral("Paused"));
    remoteFake.setMetadata(QVariantMap{
        {QStringLiteral("mpris:artUrl"),
         QStringLiteral("https://example.com/cover.jpg")}});

    missingFake.setPlaybackStatus(QStringLiteral("Paused"));
    missingFake.setMetadata(QVariantMap{
        {QStringLiteral("mpris:artUrl"),
         QStringLiteral("file:///nonexistent-dir/cover.png")}});

    // En cada bloque solo un reproductor está Playing y debe ganar.
    {
      localFake.setPlaybackStatus(QStringLiteral("Playing"));
      MediaPlayer player;
      QCOMPARE(player.artUrl(), localArt);
      localFake.setPlaybackStatus(QStringLiteral("Paused"));
    }

    {
      remoteFake.setPlaybackStatus(QStringLiteral("Playing"));
      MediaPlayer player;
      QCOMPARE(player.artUrl(),
               QUrl(QStringLiteral("https://example.com/cover.jpg")));
      remoteFake.setPlaybackStatus(QStringLiteral("Paused"));
    }

    {
      missingFake.setPlaybackStatus(QStringLiteral("Playing"));
      MediaPlayer player;
      QCOMPARE(player.artUrl(),
               QUrl(QStringLiteral("file:///nonexistent-dir/cover.png")));
    }
  }

  void priorizaReproductorQueReproduce() {
    FakeMprisPlayer paused(QStringLiteral("org.mpris.MediaPlayer2.aaaPaused"));
    FakeMprisPlayer playing(QStringLiteral("org.mpris.MediaPlayer2.zzzPlaying"));
    QVERIFY(paused.isRegistered());
    QVERIFY(playing.isRegistered());

    paused.setPlaybackStatus(QStringLiteral("Paused"));
    paused.setMetadata(QVariantMap{
        {QStringLiteral("xesam:title"), QStringLiteral("Reproductor pausado")}});

    playing.setPlaybackStatus(QStringLiteral("Playing"));
    playing.setMetadata(QVariantMap{
        {QStringLiteral("xesam:title"), QStringLiteral("Reproductor activo")}});

    MediaPlayer player;

    QCOMPARE(player.title(), QStringLiteral("Reproductor activo"));
    QCOMPARE(player.playbackStatus(), QStringLiteral("Playing"));
  }

  void controlesYSeleccionDinamica() {
    FakeMprisPlayer first(QStringLiteral("org.mpris.MediaPlayer2.aaaFirst"));
    FakeMprisPlayer second(QStringLiteral("org.mpris.MediaPlayer2.zzzSecond"));
    QVERIFY(first.isRegistered());
    QVERIFY(second.isRegistered());

    first.setPlaybackStatus(QStringLiteral("Paused"));
    first.setMetadata(QVariantMap{
        {QStringLiteral("xesam:title"), QStringLiteral("Primero")}});
    second.setPlaybackStatus(QStringLiteral("Playing"));
    second.setMetadata(QVariantMap{
        {QStringLiteral("xesam:title"), QStringLiteral("Segundo")}});

    MediaPlayer player;
    QCOMPARE(player.title(), QStringLiteral("Segundo"));

    player.playPause();
    QCOMPARE(second.playPauseCount(), 1);
    QCOMPARE(first.playPauseCount(), 0);
    QCOMPARE(player.playbackStatus(), QStringLiteral("Paused"));

    player.next();
    player.previous();
    QCOMPARE(second.nextCount(), 1);
    QCOMPARE(second.previousCount(), 1);
    QCOMPARE(first.nextCount(), 0);
    QCOMPARE(first.previousCount(), 0);

    // Al pausarse el actual, pasa al otro reproductor que sí esté sonando.
    first.setPlaybackStatus(QStringLiteral("Playing"));
    QTRY_COMPARE_WITH_TIMEOUT(player.title(), QStringLiteral("Primero"), 4000);
    QCOMPARE(player.playbackStatus(), QStringLiteral("Playing"));
  }

  void actualizaPorTimerYLimpiaAlDesaparecer() {
    auto fake = std::make_unique<FakeMprisPlayer>(
        QStringLiteral("org.mpris.MediaPlayer2.testTimer"));
    QVERIFY(fake->isRegistered());
    fake->setPlaybackStatus(QStringLiteral("Playing"));
    fake->setMetadata(QVariantMap{
        {QStringLiteral("xesam:title"), QStringLiteral("Inicial")},
        {QStringLiteral("xesam:artist"), QStringList{QStringLiteral("Autor")}}});

    MediaPlayer player;
    QCOMPARE(player.title(), QStringLiteral("Inicial"));

    QSignalSpy metadataSpy(&player, &MediaPlayer::metadataChanged);
    fake->setMetadata(QVariantMap{
        {QStringLiteral("xesam:title"), QStringLiteral("Desde timer")},
        {QStringLiteral("xesam:artist"), QStringList{QStringLiteral("Autor")}}});

    QTRY_COMPARE_WITH_TIMEOUT(player.title(), QStringLiteral("Desde timer"),
                              4000);
    QVERIFY(metadataSpy.count() >= 1);

    QSignalSpy availableSpy(&player, &MediaPlayer::playerAvailableChanged);
    fake.reset();

    QTRY_VERIFY_WITH_TIMEOUT(!player.playerAvailable(), 4000);
    QVERIFY(player.title().isEmpty());
    QVERIFY(player.artist().isEmpty());
    QVERIFY(availableSpy.count() >= 1);
  }
};

QTEST_GUILESS_MAIN(TestMediaPlayer)

#include "tst_mediaplayer.moc"
