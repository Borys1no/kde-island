
import QtQuick
import QtQuick.Window
import KdeIsland

Window {
    id: root

    width: 800
    height: 600

    visible: !windowState.blocked
    title: "KDE Island"

    color: "#252525"

    Island {
    anchors.horizontalCenter: parent.horizontalCenter
    anchors.top: parent.top
    anchors.topMargin: 20
}
}
