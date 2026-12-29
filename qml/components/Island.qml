import QtQuick

Rectangle {
    id: island

    // Estado de la isla
    property bool expanded: false

    // Estado anterior a la notificación
    property bool previousExpanded: false

    // Estado del reproductor
    property bool playing: false
    // Estado de las notificaciones
    property bool hasNotification: false
    property string notificationApp: ""
    property string notificationSummary: ""
    property string notificationBody: ""
    function restartNotificationTimer() {
        notificationTimer.stop();
        notificationTimer.start();
    }

    width: expanded ? 380 : 180
    height: expanded ? 150 : 48

    radius: expanded ? 28 : 24

    color: "#111111"
    border.width: 1
    border.color: "#292929"

    clip: true
    Timer {
        id: notificationTimer

        interval: 5000
        repeat: false

        onTriggered: {
            island.hasNotification = false;
            island.expanded = island.previousExpanded;
        }
    }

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
            island.expanded = !island.expanded;
        }
    }

    // Contenido del estado compacto
    Row {
        anchors.centerIn: parent
        spacing: 8

        opacity: island.expanded ? 0 : 1

        Behavior on opacity {
            NumberAnimation {
                duration: 150
            }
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
    // Contenido de las notificaciones
    Column {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 6

        opacity: island.hasNotification && island.expanded ? 1 : 0
        enabled: island.hasNotification && island.expanded

        Text {
            text: island.notificationApp
            color: "#55D68B"
            font.pixelSize: 11
            font.bold: true
        }

        Text {
            text: island.notificationSummary
            color: "white"
            font.pixelSize: 14
            font.bold: true
            width: parent.width
            elide: Text.ElideRight
        }

        Text {
            text: island.notificationBody
            color: "#cccccc"
            font.pixelSize: 12
            width: parent.width
            wrapMode: Text.WordWrap
            maximumLineCount: 2
            elide: Text.ElideRight
        }

        Behavior on opacity {
            NumberAnimation {
                duration: 250
            }
        }
    }

    // Reproductor multimedia
    MediaPlayer {
        anchors.fill: parent
        anchors.margins: 18

        opacity: island.expanded && !island.hasNotification ? 1 : 0
        enabled: island.expanded && !island.hasNotification

        title: mediaPlayer.title
        artist: mediaPlayer.artist
        playbackStatus: mediaPlayer.playbackStatus
        artUrl: mediaPlayer.artUrl

        onTogglePlayback: mediaPlayer.playPause()
        onNext: mediaPlayer.next()
        onPrevious: mediaPlayer.previous()

        Behavior on opacity {
            NumberAnimation {
                duration: 250
            }
        }
    }
}
