import QtQuick

Item {
    id: player

    property string title: ""
    property string artist: ""
    property string playbackStatus: "Stopped"
    property url artUrl: ""

    signal togglePlayback
    signal next
    signal previous

    Row {
        anchors.fill: parent
        spacing: 14

        Rectangle {
            width: 64
            height: 64
            radius: 12
            color: "#292B3A"

            anchors.verticalCenter: parent.verticalCenter

            Image {
                anchors.fill: parent
                source: player.artUrl
                fillMode: Image.PreserveAspectCrop
                visible: status === Image.Ready
            }

            Text {
                anchors.centerIn: parent
                text: "♫"
                color: "white"
                font.pixelSize: 30
                visible: !player.artUrl.toString() || parent.children[0].status !== Image.Ready
            }
        }

        Column {
            width: 145
            anchors.verticalCenter: parent.verticalCenter
            spacing: 6

            Text {
                text: player.title || "Sin reproducción"
                color: "white"
                font.pixelSize: 14
                font.bold: true
                elide: Text.ElideRight
                width: parent.width
            }

            Text {
                text: player.artist || "Reproductor multimedia"
                color: "#A0A0A0"
                font.pixelSize: 12
                elide: Text.ElideRight
                width: parent.width
            }
        }

        Rectangle {
            width: 36
            height: 36
            radius: 18
            color: "#292929"

            anchors.verticalCenter: parent.verticalCenter

            Text {
                anchors.centerIn: parent
                text: player.playbackStatus === "Playing" ? "Ⅱ" : "▶"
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
