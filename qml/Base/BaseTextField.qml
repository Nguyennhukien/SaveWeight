import QtQuick 2.0
import QtQuick.Controls 2.5

TextField {
    id: root
    color: "#f3f3f3"
    selectByMouse: true
    background: Rectangle {
        color: "transparent"
        border.color: root.focus ? "darkorchid"
                                 : hovered ? "#6968b0" : "#2f3d47"
        radius: 3
    }
    hoverEnabled: true      // allow get data when mouse inside object
    placeholderText: "Enter here"
    placeholderTextColor: "gainsboro"
    font.italic: root.text == "" ? true : false
    font.pixelSize: 15
    font.family: "Calibri"
    font.weight: Font.Thin
}
