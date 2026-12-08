import QtQuick

Item {
    id: unitView

    required property int tileX
    required property int tileY
    required property string kasta
    required property int owner
    property bool selected: false

    signal clicked()

    Rectangle {
        anchors.centerIn: parent
        width: parent.width * 0.7
        height: width
        radius: width / 2
        color: unitView.owner === 0 ? "#c0392b" : "#2c3e50"
        border.width: unitView.selected ? 4 : 1
        border.color: unitView.selected ? "#f1c40f" : "black"

        Text {
            anchors.centerIn: parent
            color: "white"
            font.bold: true
            text: {
                switch (unitView.kasta) {
                case "soldier":
                    return "V"
                case "shooter":
                    return "S"
                case "wingedAnt":
                    return "O"
                case "beetle":
                    return "B"
                default:
                    return "D"
                }
            }
        }
    }

    MouseArea {
        anchors.fill: parent
        onClicked: unitView.clicked()
    }
}
