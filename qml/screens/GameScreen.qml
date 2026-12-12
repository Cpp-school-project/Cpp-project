pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls.Basic
import AntWar

Item {
    id: screen

    required property GameController gameController
    readonly property int tileSize: 56
    property int selectedX: -1
    property int selectedY: -1

    signal menuClicked()

    function tileClicked(tileX, tileY) {
        if (selectedX < 0)
            return
        if (gameController.moveUnit(selectedX, selectedY, tileX, tileY))
            selectedX = selectedY = -1
    }

    function unitClicked(tileX, tileY) {
        if (selectedX >= 0 && gameController.attackUnit(selectedX, selectedY, tileX, tileY)) {
            selectedX = selectedY = -1
            return
        }
        selectedX = tileX
        selectedY = tileY
    }

    Row {
        anchors.top: parent.top
        anchors.topMargin: 16
        anchors.horizontalCenter: parent.horizontalCenter
        spacing: 12

        Button {
            text: "Menu"
            onClicked: screen.menuClicked()
        }

        Button {
            text: "Nová hra"
            onClicked: {
                screen.selectedX = screen.selectedY = -1
                screen.gameController.startGame()
            }
        }

        Text {
            anchors.verticalCenter: parent.verticalCenter
            text: "Na tahu: " + (screen.gameController.currentPlayer === 0 ? "červený" : "modrý")
            color: "white"
            font.pixelSize: 20
        }

        Button {
            text: "Přeskočit tah"
            onClicked: {
                screen.selectedX = screen.selectedY = -1
                screen.gameController.endTurn()
            }
        }
    }

    Item {
        anchors.centerIn: parent
        width: grid.width
        height: grid.height

        Grid {
            id: grid
            columns: screen.gameController.mapModel.columns

            Repeater {
                model: screen.gameController.mapModel
                delegate: TileView {
                    required property int index
                    width: screen.tileSize
                    height: screen.tileSize
                    onClicked: screen.tileClicked(index % grid.columns, Math.floor(index / grid.columns))
                }
            }
        }

        Repeater {
            model: screen.gameController.unitModel
            delegate: UnitView {
                x: tileX * screen.tileSize
                y: tileY * screen.tileSize
                width: screen.tileSize
                height: screen.tileSize
                selected: tileX === screen.selectedX && tileY === screen.selectedY
                onClicked: screen.unitClicked(tileX, tileY)
            }
        }
    }
}
