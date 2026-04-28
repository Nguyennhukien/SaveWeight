import QtQuick 2.12
import QtQuick.Controls 2.12
import QtQuick.Dialogs 1.0
import "./Base"
import AppEnums 1.0
import QtQuick.Layouts 1.12

Rectangle {
    id : root
    anchors.fill: parent
    color: "#19232d"
    Rectangle {
        id: idHeader
        width: parent.width
        height: 2
        anchors {
            top: parent.top
        }

        color: idSetting.colorNone
    }

    Rectangle {
        id: idBody
        width: parent.width
        height: parent.height - idHeader.height - idBotton.height
        anchors {
            top: idHeader.bottom
        }
        color: idSetting.colorNone

        Rectangle {
            id: idKLRec
            width: parent.width/3*2
            height: parent.height/3
            color: idSetting.colorNone
            border.color: idSetting.colorBorder
            anchors {
                top: parent.top
                left: parent.left
            }
            BaseText {
                id: idKL
                text: qsTr("0.0")
                anchors.centerIn: parent
                font.bold: true
                font.pixelSize: 50
            }
            BaseText {
                id: idUnit
                text: qsTr("Kg")
                anchors {
                    right: parent.right
                    bottom: parent.bottom
                    rightMargin: 10
                    bottomMargin: 10
                }
                font.bold: true
                font.pixelSize: 50
            }
        }
        Rectangle {
            id: idHistoryRec
            width: parent.width/3*2
            height: parent.height/3*2
            color: idSetting.colorNone
            border.color: idSetting.colorBorder
            anchors {
                top: idKLRec.bottom
                left: parent.left
            }
        }
        Rectangle {
            id: idLogRec
            width: parent.width/3
            height: parent.height
            color: idSetting.colorNone
            border.color: idSetting.colorBorder
            anchors {
                right: parent.right
                top: parent.top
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

    }

    ParameterSetting {
        id: idSetting
    }

}

/*
Rectangle {
//    width: 640
//    height: 480/2
    property bool isWrap: true
    border.color: "gray"
    color: "#19232d"
    Item {
        id: idLine1
        width: parent.width
        height: 30
        anchors {
            top: parent.top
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
                verticalCenter: idLine1.verticalCenter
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
                verticalCenter: idLine1.verticalCenter
            }
            text: "Scada"
            select: ControllerConvertAddress.typeChoose === AppEnum.SCADA
            onClicked: {
                ControllerConvertAddress.typeChoose = AppEnum.SCADA
            }
        }
        BaseRadioButton {
            id: idKepServerRadioButton
            anchors {
                left: idScadaRadioButton.right
                leftMargin: 80
                verticalCenter: idLine1.verticalCenter
            }
            text: "KepServer"
            select: ControllerConvertAddress.typeChoose === AppEnum.KEPserver
            onClicked: {
                ControllerConvertAddress.typeChoose = AppEnum.KEPserver
            }
        }

    }
    Item {
        id: idLine2Scada
        visible: ControllerConvertAddress.typeChoose === AppEnum.SCADA
        width: parent.width
        height: 30
        anchors {
            top: idLine1.bottom
            topMargin: 5
        }
        BaseTextField {
            id: idTxtPrefix
            height: idLine3.height
            placeholderText: "Prefix"
            text: Controller.prefix
            width: 150
            anchors {
                left: parent.left
                leftMargin: 20
            }
            //Component.onCompleted: idtxtScanGroup.ensureVisible(0)    // show first text if text is long
            onEditingFinished: {
                Controller.setPrefix(text)
            }
        }
        BaseTextField {
            id: idTxtStation
            height: idLine3.height
            placeholderText: "IP Station"
            text: Controller.station
            width: 150
            anchors {
                left: idTxtPrefix.right
                leftMargin: 100
                verticalCenter: idLine1.verticalCenter
            }
            onEditingFinished: {
                Controller.setStation(text)
            }
        }
        //
    }

    Item {
        id: idLine2KepServer
        visible: ControllerConvertAddress.typeChoose === AppEnum.KEPserver
        width: parent.width
        height: 30
        anchors {
            top: idLine1.bottom
            topMargin: 5
        }
        BaseTextField {
            id: idTxtPrefixKepServer
            height: idLine3.height
            placeholderText: "Prefix for Scada"
            text: Controller.prefix
            width: 150
            anchors {
                left: parent.left
                leftMargin: 20
            }
            //Component.onCompleted: idtxtScanGroup.ensureVisible(0)    // show first text if text is long
            onEditingFinished: {
                Controller.setPrefix(text)
            }
        }

        BaseText {
            id: idOffset
            width: 40
            height: 30
            text: qsTr("Offset:")
            anchors {
                left: idTxtPrefixKepServer.right
                leftMargin: 20
            }
            verticalAlignment: Text.AlignVCenter
        }
        BaseTextField {
            id: idTxtOffset
            height: idLine3.height
            //placeholderText: "Prefix"
            text: Setting.offsetModbus
            width: 70
            anchors {
                left: idOffset.right
                leftMargin: 20
            }
            horizontalAlignment: Text.AlignHCenter
            onEditingFinished: {
                Setting.setOffsetModbus(text)
            }
        }

        BaseText {
            id: idPathKepServer
            width: 100
            height: 30
            text: qsTr("Path KepServer:")
            anchors {
                left: idTxtOffset.right
                leftMargin: 30
            }
            verticalAlignment: Text.AlignVCenter
        }
        BaseTextField {
            id: idTxtKepServer
            height: idLine3.height
            //placeholderText: "Prefix"
            text: Setting.pathKepServer
            width: 300
            anchors {
                left: idPathKepServer.right
                leftMargin: 20
            }
            //horizontalAlignment: Text.AlignHCenter
            onEditingFinished: {
                Setting.setPathKepServer(text)
            }
        }
    }

    Item {
        id: idLine3
        width: parent.width
        height: 30
        clip: true
        anchors {
            top: ControllerConvertAddress.typeChoose === AppEnum.HMI ? idLine1.bottom : idLine2Scada.bottom
            topMargin: 5
        }

        BaseButton {
            id: idbtnCreate
            width: 60
            height: 30

            text: "Convert"
            anchors {
                left: parent.left
                leftMargin: 20
            }
            onClicked: {
                var result = Controller.createTextToText(ControllerConvertAddress.typeChoose, idTextInput.text)
                //idNotice.visible = true
                //idNotice.error = result
                if(result) {
                    //idNotice.strNotice = "Created!"
                    idResult.text = "Result: Created!"
                } else {
                    //idNotice.strNotice = "Error create!\nPlease to check path file, content of file.\n" + Controller.addressDulication
                    idResult.text = "Result: Error create!" + Controller.addressDulication
                    Controller.setOutputText("")
                }
                idTextOutput.text = Qt.binding(function() {return Controller.outputText})
            }
            Keys.onTabPressed: {
                idTextInput.focus = true
            }
        }
        BaseText {
            id: idResult
            width: 70
            height: 30
            text: qsTr("Result:")
            font.italic: true
            anchors {
                left: idbtnCreate.right
                leftMargin: 20
            }
            verticalAlignment: Text.AlignVCenter
        }
    }
    Item {
        id: idLine4
        width: parent.width
        height: 30
        clip: true
        anchors {
            top: idLine3.bottom
            topMargin: 5
        }
        BaseText {
            id: idInput
            width: 70
            height: 30
            text: qsTr("Input")
            font.italic: true
            anchors {
                left: parent.left
                leftMargin: 20
            }
            verticalAlignment: Text.AlignVCenter
        }
        BaseText {
            id: idOutput
            width: 70
            height: 30
            text: ControllerConvertAddress.typeChoose === AppEnum.SCADA ? qsTr("Output tag scada") : qsTr("Output KepServer")
            font.italic: true
            x: parent.width/3+15
            verticalAlignment: Text.AlignVCenter
        }
        BaseText {
            id: idOutput2
            width: 70
            height: 30
            text: ControllerConvertAddress.typeChoose === AppEnum.SCADA ? qsTr("Output tag address scada") : qsTr("Output connect KepServer")
            font.italic: true
            x: parent.width/3*2+5
            verticalAlignment: Text.AlignVCenter
        }
    }

    RowLayout {
        width: parent.width-30
        spacing: 10
        anchors {
            top: idLine4.bottom
            topMargin: 5
            bottom: parent.bottom
            bottomMargin: 5
            horizontalCenter: parent.horizontalCenter
        }
        Rectangle {
            id: idRecInput
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "transparent"
            border.color: "white"
            Flickable {
                id: idFlickInput
                anchors {
                    top: parent.top
                    bottom: parent.bottom
                    left: parent.left
                    right: parent.right
                    topMargin: 0
                    bottomMargin: 0
                    leftMargin: 5
                    rightMargin: 5
                }
                contentWidth: idTextInput.paintedWidth
                contentHeight: idTextInput.paintedHeight
                clip: true

                function ensureVisible(r)
                       {
                           if (contentX >= r.x)
                               contentX = r.x;
                           else if (contentX+width <= r.x+r.width)
                               contentX = r.x+r.width-width;
                           if (contentY >= r.y)
                               contentY = r.y;
                           else if (contentY+height <= r.y+r.height)
                               contentY = r.y+r.height-height;
                       }
                TextEdit {
                    id: idTextInput
                    width: idRecInput.width
                    //anchors.fill: parent
                    padding: 5
                    color: "#f3f3f3"
                    clip: true
                    wrapMode:  isWrap? TextEdit.WordWrap : TextEdit.NoWrap

                    font.pixelSize: 15
                    font.family: "Source code pro"  // "Source code pro"
                    font.weight: Font.Light //Thin
                    renderType: Text.NativeRendering        //Text.QtRendering//

                    text: Controller.inputText
                    selectByMouse: true
                    Keys.onPressed: {
                        console.log("idTextInput")
                        idResult.text = "Result:"
                        if (event.key === Qt.Key_Tab) {
                            console.log("test2")
                            idTextInput.insert(idTextInput.cursorPosition, "    ") // 4 khoảng trắng
                            event.accepted = true
                        }
                    }
                    onTextChanged: Controller.setInputText(text)        // loader sẽ xóa bỏ toàn bộ dữ liệu màn hình qml nên cần phải lưu lại data
                    onCursorRectangleChanged: idFlickInput.ensureVisible(cursorRectangle)
                }
                ScrollBar.vertical: ScrollBar {
                    parent: idFlickInput.parent
                    anchors {
                        top: idFlickInput.top
                        right: idFlickInput.right
                        bottom: idFlickInput.bottom
                    }
                }
            }
            MouseArea {
                enabled: !idTextInput.focus
                anchors.fill: parent
                onClicked: {
                    idTextInput.focus = true
                }
            }


        }
        Rectangle {
            id: idRecOutput
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "transparent"
            border.color: "white"
            Flickable {
                id: idFlickOutput
                anchors {
                    top: parent.top
                    bottom: parent.bottom
                    left: parent.left
                    right: parent.right
                    topMargin: 0
                    bottomMargin: 0
                    leftMargin: 5
                    rightMargin: 5
                }
                contentWidth: idTextOutput.paintedWidth
                contentHeight: idTextOutput.paintedHeight
                clip: true

                function ensureVisible(r)
                       {
                           if (contentX >= r.x)
                               contentX = r.x;
                           else if (contentX+width <= r.x+r.width)
                               contentX = r.x+r.width-width;
                           if (contentY >= r.y)
                               contentY = r.y;
                           else if (contentY+height <= r.y+r.height)
                               contentY = r.y+r.height-height;
                       }
                TextEdit {
                    id: idTextOutput
                    width: idRecOutput.width
                    //anchors.fill: parent
                    padding: 5
                    color: "#f3f3f3"
                    clip: true
                    wrapMode: isWrap? TextEdit.WordWrap : TextEdit.NoWrap

                    font.pixelSize: 15
                    font.family: "Source code pro"  // "Source code pro"
                    font.weight: Font.Light //Thin
                    renderType: Text.NativeRendering        //Text.QtRendering//

                    text: Controller.outputText
                    selectByMouse: true

                    Keys.onPressed: {
                        console.log("idTextOutput")
                        if (event.key === Qt.Key_Tab) {
                            console.log("test2")
                            idTextOutput.insert(idTextOutput.cursorPosition, "    ") // 4 khoảng trắng
                            event.accepted = true
                        }
                    }
                    onTextChanged: Controller.setOutputText(text)
                    onCursorRectangleChanged: idFlickOutput.ensureVisible(cursorRectangle)
                }
                ScrollBar.vertical: ScrollBar {
                    parent: idFlickOutput.parent
                    anchors {
                        top: idFlickOutput.top
                        right: idFlickOutput.right
                        bottom: idFlickOutput.bottom
                    }
                }
            }
            MouseArea {
                enabled: !idTextOutput.focus
                anchors.fill: parent
                onClicked: {
                    idTextOutput.focus = true
                }
            }
        }
        Rectangle {
            id: idRecOutput2
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "transparent"
            border.color: "white"
            Flickable {
                id: idFlickOutput2
                anchors {
                    top: parent.top
                    bottom: parent.bottom
                    left: parent.left
                    right: parent.right
                    topMargin: 0
                    bottomMargin: 0
                    leftMargin: 5
                    rightMargin: 5
                }
                contentWidth: idTextOutput2.paintedWidth
                contentHeight: idTextOutput2.paintedHeight
                clip: true

                function ensureVisible(r)
                       {
                           if (contentX >= r.x)
                               contentX = r.x;
                           else if (contentX+width <= r.x+r.width)
                               contentX = r.x+r.width-width;
                           if (contentY >= r.y)
                               contentY = r.y;
                           else if (contentY+height <= r.y+r.height)
                               contentY = r.y+r.height-height;
                       }
                TextEdit {
                    id: idTextOutput2
                    width: idRecOutput2.width
                    //anchors.fill: parent
                    padding: 5
                    color: "#f3f3f3"
                    clip: true
                    wrapMode:  isWrap? TextEdit.WordWrap : TextEdit.NoWrap

                    font.pixelSize: 15
                    font.family: "Source code pro"  // "Source code pro"
                    font.weight: Font.Light //Thin
                    renderType: Text.NativeRendering        //Text.QtRendering//

                    text: Controller.outputText2
                    selectByMouse: true

                    Keys.onPressed: {
                        console.log("idTextOutput")
                        if (event.key === Qt.Key_Tab) {
                            console.log("test2")
                            idTextOutput2.insert(idTextOutput2.cursorPosition, "    ") // 4 khoảng trắng
                            event.accepted = true
                        }
                    }
                    onTextChanged: Controller.setOutputText2(text)
                    onCursorRectangleChanged: idFlickOutput2.ensureVisible(cursorRectangle)
                }
                ScrollBar.vertical: ScrollBar {
                    parent: idFlickOutput2.parent
                    anchors {
                        top: idFlickOutput2.top
                        right: idFlickOutput2.right
                        bottom: idFlickOutput2.bottom
                    }
                }
            }
            MouseArea {
                enabled: !idTextOutput2.focus
                anchors.fill: parent
                onClicked: {
                    idTextOutput2.focus = true
                }
            }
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
    /*
            Controller.setPathTxt(idTextPath.text)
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
        idTextInput.forceActiveFocus()
        //ControllerConvertAddress.typeChoose = AppEnum.KEPserver
    }
    Connections {
        target: ControllerConvertAddress
        onTypeChooseChanged: {
            console.log("onTypeChooseChanged")
            idResult.text = "Result:"
        }
    }
}*/
