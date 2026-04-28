import QtQuick 2.12
import QtQuick.Controls 2.12
import QtGraphicalEffects 1.0

Item {
    id: root
    implicitWidth: idBackground.height + idText.contentWidth + margin
    implicitHeight: 30
    property alias text: idText.text
    property color backgroundDefaultColor: "#404244"
    property color backgroundFocusColor: "darkslategray"
    property color backgroundPressedColor: Qt.darker(backgroundDefaultColor, 1.4)
    property color backgroundToggleColor: "blue"
    property color contentItemTextColor: "#f3f3f3"
    property bool _pressed: false
    property bool allowToggle: false
    property bool toggle: false && allowToggle
    property bool select: false
    property int d: 20
    property int margin: 5
    signal clicked();
    signal pressed();

    activeFocusOnTab: true

    MouseArea {
        id: idMouse
        anchors.fill: parent
        hoverEnabled: true

        onClicked: {
            _clicked()
        }
        onPressed: {
            _pressed = true
            root.pressed();
            root.forceActiveFocus()
        }
        onReleased: {
            _pressed = false
        }
        onCanceled: {
            _pressed = false
        }
    }
    Keys.onSpacePressed: _clicked()
    Keys.onEnterPressed: _clicked()

    function _clicked() {
        root.clicked()
        toggle = !toggle
    }

    Rectangle {
        id: idBackground
        radius: idBackground.width/2
        width: d
        height: width
        anchors.verticalCenter: root.verticalCenter
        border.width: 2
        opacity: enabled ? 1 : 0.3
        color: root.toggle && allowToggle || root.select ? root.backgroundToggleColor
                                             : root.focus ? root.backgroundFocusColor
                                                          : root.backgroundDefaultColor
        border.color: root.focus ? "darkorchid" : "#a19c9c"//backgroundDefaultColor darkorchid
//        layer.enabled: true
//        layer.effect: DropShadow {
//            transparentBorder: true
//            color: root._pressed ? root.backgroundPressedColor : root.backgroundDefaultColor
//        }
    }

    Rectangle {
        id: idGradient

        visible: idMouse.containsMouse
        anchors.fill: idBackground
        anchors {
            left: parent.left
            leftMargin: idBackground.border.width
            right: parent.right
            rightMargin: idBackground.border.width
            top: parent.top
            topMargin: idBackground.border.width
            bottom: parent.bottom
            bottomMargin: idBackground.border.width
        }

        radius: idBackground.radius
        gradient: Gradient {
            GradientStop {position: 0.0; color: "transparent"}
            GradientStop {position: 1.0; color: "black"}
        }
    }
    Text {
        id: idText
        anchors {
            verticalCenter: idBackground.verticalCenter
            left: idBackground.right
            leftMargin: margin
        }

        color: root.contentItemTextColor
        font.pixelSize: 15
        font.family: "Calibri"
        font.weight: Font.Thin
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
    }
}

/*
RadioButton {
    id: root
    text: qsTr("Button")
    property int size: 5
    icon.height: 30
    icon.width: 30

    property color backgroundDefaultColor: "#404244"
    property color backgroundFocusColor: "darkslategray"
    property color backgroundPressedColor: Qt.darker(backgroundDefaultColor, 1.4)
    property color contentItemTextColor: "#f3f3f3"

    scale: 0.5
    contentItem: Text {
        text: root.text
        color: root.contentItemTextColor
        font.pixelSize: 15
        font.family: "Calibri"
        font.weight: Font.Thin
        horizontalAlignment: Text.AlignRight
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
    }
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

*/
