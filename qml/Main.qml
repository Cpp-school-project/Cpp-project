pragma ComponentBehavior: Bound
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

    StackView {
        id: stack
        anchors.fill: parent
        initialItem: MainMenu {
            onStartClicked: {
                window.gameController.startGame()
                stack.push(gameScreen)
            }
        }
    }

    Component {
        id: gameScreen
        GameScreen {
            gameController: window.gameController
            onMenuClicked: stack.pop()
        }
    }
}
