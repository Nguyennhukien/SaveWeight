import QtQuick 2.12
import QtQuick.Controls 2.12

ComboBox {
    id: control
    height: 35
    anchors {
        right: parent.right
        verticalCenter: parent.verticalCenter
    }
    model: ["Port 1", "Port 2", "Port 3", "Port 4", "Port 5", "Port 6", "Port 7", "Port 8", "Port 9", "Port 10"]

    delegate: ItemDelegate {    // hiện thị ở danh sách
        width: control.width
        contentItem: Text {
            text: modelData
            color: idSetting.colorText
            font: control.font
            elide: Text.ElideRight
            verticalAlignment: Text.AlignVCenter
        }
        highlighted: control.highlightedIndex === index

        background: Rectangle {
            color: highlighted ? "#2980b9" : idSetting.colorBackground
            radius: 2
        }

    }

    indicator: Canvas {
        id: canvas
        x: control.width - width - control.rightPadding
        y: control.topPadding + (control.availableHeight - height) / 2
        width: 12
        height: 8
        contextType: "2d"

        Connections {
            target: control
            onPressedChanged: canvas.requestPaint()
        }

        onPaint: {
            context.reset();
            context.moveTo(0, 0);
            context.lineTo(width, 0);
            context.lineTo(width / 2, height);
            context.closePath();
            context.fillStyle = idSetting.colorBorder//control.pressed ? "#17a81a" : "#21be2b";
            context.fill();
        }
    }

    contentItem: Text {     // hiện thị ở ngoài khi chưa click vào ComboBox
        leftPadding: 5
        rightPadding: control.indicator.width + control.spacing

        text: control.displayText
        font: control.font
        color: idSetting.colorText// control.pressed ? "#17a81a" : "#21be2b"
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
    }

    background: Rectangle {  // hiện thị ở ngoài khi chưa click vào ComboBox
        implicitWidth: 120
        implicitHeight: 30
        border.color: idSetting.colorBorder//control.pressed ? "#17a81a" : "#21be2b"
        border.width: control.visualFocus ? 2 : 1
        color: idSetting.colorBackground
        radius: 2
    }

    popup: Popup {
        y: control.height - 1
        width: control.width
        implicitHeight: contentItem.implicitHeight
        padding: 1

        contentItem: ListView {
            clip: true
            implicitHeight: contentHeight
            model: control.popup.visible ? control.delegateModel : null
            currentIndex: control.highlightedIndex

            ScrollIndicator.vertical: ScrollIndicator { }
        }

        background: Rectangle {
            color: idSetting.colorBackground
            border.color: idSetting.colorBorder
            radius: 2
        }
    }
}
