import QtQuick
import QtQuick.Controls.Basic
import AntWar

ApplicationWindow {
    id: window

    required property GameController gameController

    width: 1280
    height: 720
    minimumWidth: width
    maximumWidth: width
    minimumHeight: height
    maximumHeight: height
    visible: true
    title: "Válka mravenišť"

    GameScreen {
        anchors.fill: parent
        gameController: window.gameController
    }
}
