import QtQuick 2.0
import QtGraphicalEffects 1.0
import QtQuick.Controls 2.5

Button {
    id: root
    text: qsTr("Button")

    property color backgroundDefaultColor: "#404244"
    property color backgroundFocusColor: "darkslategray"
    property color backgroundPressedColor: Qt.darker(backgroundDefaultColor, 1.4)
    property color contentItemTextColor: "#f3f3f3"

    contentItem: Text {
        text: root.text
        color: root.contentItemTextColor
        font.pixelSize: 15
        font.family: "Calibri"
        font.weight: Font.Thin
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
    }
    horizontalPadding: 0
    verticalPadding: 0

    //highlighted: true
    hoverEnabled: true      // allow get data when mouse inside object
    background: Rectangle {
        id: rec
        radius: 5
        implicitWidth: 100
        implicitHeight: 30
        opacity: enabled ? 1 : 0.3

        color: root.down ? root.backgroundPressedColor
                         : root.focus ? root.backgroundFocusColor
                                      : root.backgroundDefaultColor
        border.color: root.focus ? "darkorchid"
                                 : hovered ? "#6968b0" : "#a19c9c"//backgroundDefaultColor

        layer.enabled: true
        layer.effect: DropShadow {
            transparentBorder: true
            color: root.down ? root.backgroundPressedColor : root.backgroundDefaultColor
        }
        Rectangle {
            id: idGradient

            visible: root.hovered       // when mouse is inside object
            anchors.fill: parent
            anchors {
                left: parent.left
                leftMargin: rec.border.width
                right: parent.right
                rightMargin: rec.border.width
                top: parent.top
                topMargin: rec.border.width
                bottom: parent.bottom
                bottomMargin: rec.border.width
            }

            radius: rec.radius
            gradient: Gradient {
                GradientStop {position: 0.0; color: "transparent"}
                GradientStop {position: 1.0; color: "black"}
            }
        }
    }
}
