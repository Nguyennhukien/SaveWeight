import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Dialogs 1.0
import "./Base"
import AppEnums 1.0

Rectangle {
    anchors.fill: parent
    color: idSetting.colorBackground

    Rectangle {
        id: idHeader
        width: parent.width
        height: 2
        color: idSetting.colorNone
    }

    Rectangle {
        id: idBodyRec
        width: parent.width
        height: parent.height - idHeader.height - idBotton.height
        anchors {
            top: idHeader.bottom
        }
        color: idSetting.colorNone
        border.color: idSetting.colorBorder

        Item {
            id: idParameter
            width: 350
            anchors {
                horizontalCenter: parent.horizontalCenter
                top: parent.top
                bottom: parent.bottom
                topMargin: 20
                bottomMargin: 20
            }
            Row {
                width: parent.width
                height: parent.height
                Item {
                    width: parent.width
                    height: 35
                    BaseText {
                        anchors {
                            left: parent.left
                            verticalCenter: parent.verticalCenter
                        }

                        text: qsTr("Port")
                        width: 150
                        height: parent.height
                    }
                    BaseComboBox {
                        model: ["Port 1", "Port 2", "Port 3", "Port 4", "Port 5", "Port 6", "Port 7", "Port 8", "Port 9", "Port 10"]
                        Component.onCompleted: {
                            currentIndex = indexOfValue("Port 3")
                        }
                        onAccepted: {
                            console.log("Test")
                        }
                    }

/*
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
                    }*/

                }
            }
        }

    }

    Rectangle {
        id: idBotton
        width: parent.width
        height: 30
        anchors {
            bottom: parent.bottom
        }
        color: idSetting.colorNone
        border.color: idSetting.colorBorder

    }

    ParameterSetting {
        id: idSetting
    }
}

/*
Rectangle {
//    width: 640
//    height: 480/2
    border.color: "gray"
    color: "#19232d"
    Item {
        id: idLine1
        width: parent.width
        height: 30
        anchors {
            top: parent.top
            topMargin: 20
        }

        BaseText {
            id: idSelectText
            width: 70
            height: 30
            text: qsTr("Path file:")
            anchors {
                left: parent.left
                leftMargin: 20
            }
            verticalAlignment: Text.AlignVCenter
        }
        BaseTextField {
            id: idTextPath
            height: idSelectText.height
            text: Controller.pathTxt
            anchors {
                left: idSelectText.right
                leftMargin: 10
                right: idbtnBrowser.left
                rightMargin: 10
                verticalCenter: idSelectText.verticalCenter
            }
            //wrapMode: TextInput.WrapAnywhere
            Component.onCompleted: idTextPath.ensureVisible(0)    // show first text if text is long
            onEditingFinished: {
                Controller.setPathTxt(text)
                Controller.savePath()
            }
        }

        BaseButton {
            id: idbtnBrowser
            width: 100
            height: 30
            text: "Browser"
            anchors {
                right: parent.right
                rightMargin: 20
                verticalCenter: idSelectText.verticalCenter
            }
            onClicked: {
                //CTL.getBrowser()
                fileDialog.open()
            }
        }
    }

    Item {
        id: idLine2
        width: parent.width
        height: 30
        anchors {
            top: idLine1.bottom
            topMargin: 5
        }

        BaseText {
            id: idScanGroup
            width: 70
            height: 30
            text: qsTr("ScanGroup:")
            anchors {
                left: parent.left
                leftMargin: 20
            }
            verticalAlignment: Text.AlignVCenter
        }
        BaseTextField {
            id: idtxtScanGroup
            height: idLine2.height
            text: Controller.scanGroup
            width: 150
            anchors {
                left: idScanGroup.right
                leftMargin: 10
                verticalCenter: idLine2.verticalCenter
            }
            Component.onCompleted: idtxtScanGroup.ensureVisible(0)    // show first text if text is long
            onEditingFinished: {
                Controller.setScanGroup(text)
            }
        }
    }

    Item {
        id: idLine3
        width: parent.width
        height: 30
        anchors {
            top: idLine2.bottom
            topMargin: 5
        }
        BaseText {
            id: idChooseType
            width: 70
            height: 30
            text: qsTr("Type:")
            anchors {
                left: parent.left
                leftMargin: 20
            }
            verticalAlignment: Text.AlignVCenter
        }

        BaseRadioButton {
            id: idHMIRadioButton
            anchors {
                left: idChooseType.right
                leftMargin: 10
                verticalCenter: idLine3.verticalCenter
            }
            text: "HMI"
            select: ControllerConvertAddress.typeChoose === AppEnum.HMI
            onClicked: {
                ControllerConvertAddress.typeChoose = AppEnum.HMI
            }
        }
        BaseRadioButton {
            id: idScadaRadioButton
            anchors {
                left: idHMIRadioButton.right
                leftMargin: 80
                verticalCenter: idLine3.verticalCenter
            }
            text: "Scada"
            select: ControllerConvertAddress.typeChoose === AppEnum.SCADA
            onClicked: {
                ControllerConvertAddress.typeChoose = AppEnum.SCADA
            }
        }
        BaseTextField {
            id: idTxtPrefix
            visible: ControllerConvertAddress.typeChoose === AppEnum.SCADA
            height: idLine2.height
            placeholderText: "Prefix"
            text: Controller.prefix
            width: 150
            anchors {
                left: idScadaRadioButton.right
                leftMargin: 100
                verticalCenter: idLine3.verticalCenter
            }
            Component.onCompleted: idtxtScanGroup.ensureVisible(0)    // show first text if text is long
            onEditingFinished: {
                Controller.setPrefix(text)
            }
        }
        BaseTextField {
            id: idTxtStation
            visible: ControllerConvertAddress.typeChoose === AppEnum.SCADA
            height: idLine2.height
            placeholderText: "IP Station"
            text: Controller.station
            width: 150
            anchors {
                left: idTxtPrefix.right
                leftMargin: 100
                verticalCenter: idLine3.verticalCenter
            }
            Component.onCompleted: idtxtScanGroup.ensureVisible(0)    // show first text if text is long
            onEditingFinished: {
                Controller.setStation(text)
            }
        }
    }

    BaseButton {
        visible: true
        id: idbtnCreate
        width: 250
        height: 30
        text: "Create from Text"
        anchors {
            bottom: parent.bottom
            bottomMargin: 20
            horizontalCenter: parent.horizontalCenter
        }
        onClicked: {
            var result = Controller.createFromTxt()
            idNotice.visible = true
            idNotice.error = result
            if(result) {
                idNotice.strNotice = "Created!"
            } else {
                idNotice.strNotice = "Error create!\nPlease to check path file, content of file.\n" + Controller.addressDulication
            }
        }
    }
    BaseButton2 {
        visible: false
        anchors {
            left: idbtnCreate.right
            rightMargin: 10
            top: idbtnCreate.top
        }
        text: "test test"
        width: 200
        mouse.onClicked: {
            console.log("test test")
        }
    }

    FileDialog {
        id: fileDialog
        title: "Please choose a file"
        folder: Controller.pathFolderTxt   ;//"file:///I:/folder_parent/folder_childer/"     ;//shortcuts.home
        nameFilters: ["txt (*txt)", ". (*)"]
        onAccepted: {       //https://www.w3schools.com/jsref/jsref_obj_string.asp
            console.log("You chose: " + fileDialog.fileUrls)
            var path = fileDialog.fileUrls[0]
            idTextPath.text = path.substr(8,path.length-8)     // file:///C:/Users/CTCT/Desktop/03_Code/Message100.xlsx
            /*
              path C:/Users/CTCT/Desktop/03_Code/Message100.xlsx
              or C:\Users\CTCT\Desktop\03_Code\Message100.xlsx
              */
/*            Controller.setPathTxt(idTextPath.text)
            Controller.savePath()
            idTextPath.text = Qt.binding(function() {return Controller.pathTxt})
        }
        onRejected: {
            console.log("Canceled")
        }
    }
    Notice {
        id: idNotice
        visible: false
    }
    Component.onCompleted: {
        idTextPath.forceActiveFocus()
    }
}

*/
