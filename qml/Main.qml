import QtQuick
import QtQuick.Window
import KdeIsland

Window {
    id: root

    width: island.width
    height: island.height

    visible: !windowState.blocked
    title: "KDE Island"

    color: "transparent"

    flags: Qt.FramelessWindowHint |
           Qt.WindowStaysOnTopHint |
           Qt.Tool

    Island {
        id: island

        anchors.centerIn: parent
    }
}