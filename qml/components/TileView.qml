import QtQuick

Rectangle {
    id: tile

    required property string terrain

    signal clicked()

    border.width: 1
    border.color: "#40000000"
    color: {
        switch (terrain) {
        case "sand":
            return "#e2c98f"
        case "stone":
            return "#8c8c8c"
        case "leaf":
            return "#b5651d"
        case "water":
            return "#4a90d9"
        default:
            return "#6ab04c"
        }
    }

    MouseArea {
        anchors.fill: parent
        onClicked: tile.clicked()
    }
}
