
import QtQuick

Rectangle {
    id: island

    // Estado de la isla
    property bool expanded: false

    // Estado del reproductor
    property bool playing: false

    width: expanded ? 360 : 180
    height: expanded ? 120 : 48

    radius: expanded ? 28 : 24

    color: "#111111"
    border.width: 1
    border.color: "#292929"

    clip: true

    // Animaciones del contenedor
    Behavior on width {
        NumberAnimation {
            duration: 350
            easing.type: Easing.OutCubic
        }
    }

    Behavior on height {
        NumberAnimation {
            duration: 350
            easing.type: Easing.OutCubic
        }
    }

    Behavior on radius {
        NumberAnimation {
            duration: 350
            easing.type: Easing.OutCubic
        }
    }

    // Detectar clics para expandir y contraer
    MouseArea {
        anchors.fill: parent

        onClicked: {
            island.expanded = !island.expanded
        }
    }

    // Contenido del estado compacto
    Row {
        anchors.centerIn: parent
        spacing: 8

        opacity: island.expanded ? 0 : 1

        Behavior on opacity {
            NumberAnimation { duration: 150 }
        }

        Rectangle {
            width: 7
            height: 7
            radius: 4
            color: "#55D68B"
            anchors.verticalCenter: parent.verticalCenter
        }

        Text {
            text: "KDE Island"
            color: "white"
            font.pixelSize: 13
            anchors.verticalCenter: parent.verticalCenter
        }
    }


    // Reproductor multimedia
    MediaPlayer {
        anchors.fill: parent
        anchors.margins: 18

        opacity: island.expanded ? 1 : 0
        enabled: island.expanded

        playing: island.playing

        onTogglePlayback: {
            island.playing = !island.playing
        }

        Behavior on opacity {
            NumberAnimation {
                duration: 250
            }
        }
    }


    
}
