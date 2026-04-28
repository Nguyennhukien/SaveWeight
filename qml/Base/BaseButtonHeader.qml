import QtQuick 2.0
import QtGraphicalEffects 1.0
import QtQuick.Controls 2.5

Button {
    id: root
    text: qsTr("Button")

    property color backgroundDefaultColor: "#404244"
    property color backgroundFocusColor: "#19232d"//"darkslategray"
    property color backgroundPressedColor: Qt.darker(backgroundDefaultColor, 1.4)
    property color contentItemTextColor: "#f3f3f3"
    property bool active: false

    contentItem: Text {
        text: root.text
        color: root.contentItemTextColor
        font.pixelSize: root.active ? 17 : 15
        //font.bold: root.active        // not use when has font.weight
        font.family: "Calibri"
        font.weight: active ? Font.Bold : Font.Thin
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
        Component.onCompleted: {
            //console.log("contentItem ", active)
        }

    }
    hoverEnabled: true      // allow get data when mouse inside object
    background: Rectangle {
        radius: 2
        implicitWidth: 100
        implicitHeight: 40
        opacity: enabled ? 1 : 0.3
        //border.color: root.focus ? root.backgroudPressedColor : root.backgroudDefaultColor
        color: root.down ? root.backgroundPressedColor
                         : focus || active ? root.backgroundFocusColor
                                           : root.backgroundDefaultColor
        border.color: root.focus ? "blueviolet"
                                 : hovered ? "#6968b0" : backgroundDefaultColor

        layer.enabled: true
        layer.effect: DropShadow {
            transparentBorder: true
            color: root.down ? root.backgroundPressedColor : root.backgroundDefaultColor
        }

    }
}
