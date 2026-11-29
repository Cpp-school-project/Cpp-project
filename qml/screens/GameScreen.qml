import QtQuick
import QtQuick.Controls.Basic
import AntWar

Item {
    id: screen

    required property GameController gameController

    Button {
        anchors.top: parent.top
        anchors.topMargin: 16
        anchors.horizontalCenter: parent.horizontalCenter
        text: "Nová hra"
        onClicked: screen.gameController.startGame()
    }

    Grid {
        anchors.centerIn: parent
        columns: screen.gameController.mapModel.columns

        Repeater {
            model: screen.gameController.mapModel
            delegate: TileView {}
        }
    }
}
