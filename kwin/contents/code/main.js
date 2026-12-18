
"use strict";

// Estado enviado anteriormente a KDE Island.
// null significa que todavía no hemos enviado ninguno.
var lastBlocked = null;

var lastExternalWindow = null;

// Ventanas que estamos observando.
var trackedWindows = [];

function getBlockedState() {
      var activeWindow = workspace.activeWindow;

      // Si la ventana activa no es KDE Island, actualizar la referencia.
      if (activeWindow &&
            activeWindow.caption.indexOf("KDE Island") === -1) {
            lastExternalWindow = activeWindow;
      }

      // Usar la última ventana externa conocida.
      var window = lastExternalWindow;

      // Si no hay ninguna ventana externa, mostramos la isla.
      if (!window) {
            return false;
      }

      var maximized = window.maximizeMode === 3;
      var fullscreen = window.fullScreen;

      return maximized || fullscreen;
}

function positionIsland(window) {
      if (!window) {
            return;
      }



      if (window.caption.indexOf("KDE Island") === -1) {
            return;
      }
      window.skipTaskbar = true;

      var area = workspace.clientArea(KWin.PlacementArea, window);

      var x = area.x + (area.width - window.width) / 2;
      var y = area.y + 8;

      // Evitar cambios de geometría innecesarios.
      if (Math.abs(window.x - x) < 1 &&
            Math.abs(window.y - y) < 1) {
            return;
      }

      window.frameGeometry = {
            x: x,
            y: y,
            width: window.width,
            height: window.height
      };

      print("KDE Island: posición actualizada.");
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

      // Mantener KDE Island centrada al cambiar su tamaño.
      window.frameGeometryChanged.connect(function () {
            positionIsland(window);
      });

      // Reposicionar si Qt oculta y muestra la misma superficie.
      // En Wayland con Qt 6.11 la superficie se recrea y llega windowAdded.
      window.hiddenChanged.connect(function () {
            if (!window.hidden) {
                  positionIsland(window);
            }
      });

      // El título puede llegar después de windowAdded.
      window.captionChanged.connect(function () {
            positionIsland(window);
      });

      // Posicionar la ventana al detectarla.
      positionIsland(window);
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
      if (window && window.caption.indexOf("KDE Island") !== -1) {
            print("KDE Island: ventana detectada de nuevo.");
      }

      trackWindow(window);
      updateIsland();
});

workspace.windowRemoved.connect(function (window) {
      untrackWindow(window);
      updateIsland();
});

// Detectar cambios de ventana activa.
workspace.windowActivated.connect(function (window) {
      if (window && window.caption.indexOf("KDE Island") === -1) {
            lastExternalWindow = window;
      }

      updateIsland();
});

// Estado inicial.
updateIsland();

print("KDE Island: monitor de ventanas iniciado.");
