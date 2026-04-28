import QtQuick 2.12
import QtQuick.Controls 2.5
import QtGraphicalEffects 1.0

Rectangle {
    id: root
    implicitWidth: 100
    implicitHeight: 30
    property string text: "text"
    property color backgroundDefaultColor: "#404244"
    property color backgroundFocusColor: "darkslategray"
    property color backgroundPressedColor: Qt.darker(backgroundDefaultColor, 1.4)
    property color contentItemTextColor: "#f3f3f3"
    property alias mouse: idMouse

    radius: 5
    opacity: enabled ? 1 : 0.3

    activeFocusOnTab: true
    color: root.down ? root.backgroundPressedColor
                     : root.focus ? root.backgroundFocusColor
                                  : root.backgroundDefaultColor
    layer.enabled: true
    layer.effect: DropShadow {
        transparentBorder: true
        color: root.down ? root.backgroundPressedColor : root.backgroundDefaultColor
    }
    border.color: root.focus ? "darkorchid" : "#a19c9c"//backgroundDefaultColor
    MouseArea {
        id: idMouse
        anchors.fill: parent
        onClicked: {

        }
        onPressed: root.forceActiveFocus()
        hoverEnabled: true
    }
    Rectangle {
        id: idGradient

        visible: idMouse.containsMouse
        anchors.fill: parent
        anchors {
            left: parent.left
            leftMargin: root.border.width
            right: parent.right
            rightMargin: root.border.width
            top: parent.top
            topMargin: root.border.width
            bottom: parent.bottom
            bottomMargin: root.border.width
        }

        radius: root.radius
        gradient: Gradient {
            GradientStop {position: 0.0; color: "transparent"}
            GradientStop {position: 1.0; color: "black"}
        }
    }
    Text {
        id: idText
        anchors.fill: parent
        text: qsTr(root.text)
        color: root.contentItemTextColor
        font.pixelSize: 15
        font.family: "Calibri"
        font.weight: Font.Thin
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
    }
}
