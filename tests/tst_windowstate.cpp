
#include "../src/core/WindowState.h"
#include <QSignalSpy>
#include <QtTest>

class TestWindowState : public QObject {
  Q_OBJECT

private slots:
  void estadoInicial() {
    WindowState windowState;

    QCOMPARE(windowState.blocked(), false);
  }
  void bloquearVentana() {
    WindowState windowState;

    windowState.setBlocked(true);

    QCOMPARE(windowState.blocked(), true);
  }
  void desbloquearVentana() {
    WindowState windowState;

    windowState.setBlocked(true);
    windowState.setBlocked(false);

    QCOMPARE(windowState.blocked(), false);
  }
  void noEmitirSenalSiElEstadoNoCambia() {
    WindowState windowState;

    QSignalSpy spy(&windowState, &WindowState::blockedChanged);

    windowState.setBlocked(true);
    QCOMPARE(spy.count(), 1);

    windowState.setBlocked(true);
    QCOMPARE(spy.count(), 1);
  }
};

QTEST_GUILESS_MAIN(TestWindowState)

#include "tst_windowstate.moc"
