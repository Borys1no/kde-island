
import QtQuick

Rectangle {
    id: island

    // Estado de la isla
    property bool expanded: false

    // Dimensiones según el estado
    width: expanded ? 360 : 180
    height: expanded ? 120 : 48

    radius: expanded ? 28 : 24

    color: "#111111"

    border.width: 1
    border.color: "#292929"

    // Animación del ancho
    Behavior on width {
        NumberAnimation {
            duration: 350
            easing.type: Easing.OutCubic
        }
    }

    // Animación de la altura
    Behavior on height {
        NumberAnimation {
            duration: 350
            easing.type: Easing.OutCubic
        }
    }

    // Animación de las esquinas
    Behavior on radius {
        NumberAnimation {
            duration: 350
            easing.type: Easing.OutCubic
        }
    }

    // Texto de la isla
    Text {
        anchors.centerIn: parent

        text: "KDE Island"
        color: "white"

        opacity: island.expanded ? 1 : 0

        Behavior on opacity {
            NumberAnimation {
                duration: 200
            }
        }
    }

    // Detectar clics
    MouseArea {
        anchors.fill: parent

        onClicked: {
            island.expanded = !island.expanded
        }
    }
}
