import QtQuick
import QtQuick.Controls.Basic

Rectangle {
    id: menu

    signal startClicked()

    color: "#3e2a1e"

    Column {
        anchors.centerIn: parent
        spacing: 20

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "Válka mravenišť"
            color: "white"
            font.pixelSize: 48
            font.bold: true
        }

        Button {
            anchors.horizontalCenter: parent.horizontalCenter
            width: 200
            text: "Nová hra"
            onClicked: menu.startClicked()
        }

        Button {
            anchors.horizontalCenter: parent.horizontalCenter
            width: 200
            text: "Konec"
            onClicked: Qt.quit()
        }
    }
}
