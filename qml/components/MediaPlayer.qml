
import QtQuick

Item {
    id: player

    // Estado recibido desde Island.qml
    property bool playing: false

    // Avisar cuando se pulsa reproducción
    signal togglePlayback()

    Row {
        anchors.fill: parent
        spacing: 14

        // Portada ficticia
        Rectangle {
            width: 64
            height: 64
            radius: 12
            color: "#292B3A"

            anchors.verticalCenter: parent.verticalCenter

            Text {
                anchors.centerIn: parent
                text: "♫"
                color: "white"
                font.pixelSize: 30
            }
        }

        // Información musical
        Column {
            width: 145
            anchors.verticalCenter: parent.verticalCenter
            spacing: 6

            Text {
                text: "Midnight City"
                color: "white"
                font.pixelSize: 14
                font.bold: true
                elide: Text.ElideRight
                width: parent.width
            }

            Text {
                text: "M83"
                color: "#A0A0A0"
                font.pixelSize: 12
            }

            Rectangle {
                width: parent.width
                height: 3
                radius: 2
                color: "#444444"

                Rectangle {
                    width: parent.width * 0.38
                    height: parent.height
                    radius: 2
                    color: "#55D68B"
                }
            }
        }

        // Botón de reproducción
        Rectangle {
            width: 36
            height: 36
            radius: 18
            color: "#292929"

            anchors.verticalCenter: parent.verticalCenter

            Text {
                anchors.centerIn: parent
                text: player.playing ? "Ⅱ" : "▶"
                color: "white"
                font.pixelSize: 16
            }

            MouseArea {
                anchors.fill: parent
                onClicked: player.togglePlayback()
            }
        }
    }
}
