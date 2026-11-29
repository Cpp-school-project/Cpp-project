import QtQuick

Rectangle {
    required property string terrain

    width: 56
    height: 56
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
}
