
"use strict";

// Estado enviado anteriormente a KDE Island.
// null significa que todavía no hemos enviado ninguno.
var lastBlocked = null;

// Ventanas que estamos observando.
var trackedWindows = [];

function getBlockedState() {
      var activeWindow = workspace.activeWindow;

      // Si no hay ventana activa, mostramos la isla.
      if (!activeWindow) {
            return false;
      }

      // No ocultar KDE Island cuando ella misma está activa.
      if (activeWindow.caption.indexOf("KDE Island") !== -1) {
            return false;
      }

      // MaximizeFull = 3: maximizada horizontal y verticalmente.
      var maximized = activeWindow.maximizeMode === 3;

      // Pantalla completa.
      var fullscreen = activeWindow.fullScreen;

      return maximized || fullscreen;
}

function updateIsland() {
      var blocked = getBlockedState();

      // Evitamos enviar mensajes repetidos.
      if (blocked === lastBlocked) {
            return;
      }

      lastBlocked = blocked;

      print("KDE Island: blocked = " + blocked);

      callDBus(
            "org.kde.KdeIsland",
            "/KdeIsland",
            "org.kde.KdeIsland",
            "setBlocked",
            blocked
      );
}

function trackWindow(window) {
      if (!window || trackedWindows.indexOf(window) !== -1) {
            return;
      }

      trackedWindows.push(window);

      window.maximizedChanged.connect(updateIsland);
      window.fullScreenChanged.connect(updateIsland);
}

function untrackWindow(window) {
      var index = trackedWindows.indexOf(window);

      if (index !== -1) {
            trackedWindows.splice(index, 1);
      }
}

// Observar ventanas que ya existen.
var windows = workspace.stackingOrder;

for (var i = 0; i < windows.length; i++) {
      trackWindow(windows[i]);
}

// Observar ventanas nuevas y eliminadas.
workspace.windowAdded.connect(function (window) {
      trackWindow(window);
      updateIsland();
});

workspace.windowRemoved.connect(function (window) {
      untrackWindow(window);
      updateIsland();
});

// Detectar cambios de ventana activa.
workspace.windowActivated.connect(function (window) {
      updateIsland();
});

// Estado inicial.
updateIsland();

print("KDE Island: monitor de ventanas iniciado.");
