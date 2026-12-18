import QtQuick
import QtQuick.Window
import KdeIsland

Window {
    id: root

    width: island.width
    height: island.height

    visible: !windowState.blocked || island.hasNotification
    title: "KDE Island"

    color: "transparent"

    flags: Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint | Qt.Tool

    Island {
        id: island

        anchors.centerIn: parent
    }
    Connections {
        target: notificationReceiver

        function onNotificationReceived(appName, summary, body) {
            root.raise();
            if (!island.hasNotification) {
                island.previousExpanded = island.expanded;
            }

            island.notificationApp = appName;
            island.notificationSummary = summary;
            island.notificationBody = body;

            island.hasNotification = true;
            island.expanded = true;

            island.restartNotificationTimer();
        }
    }
}
