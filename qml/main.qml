import QtQuick 2.9
import QtQuick.Window 2.2
import QtQuick.Controls 2.5
import "./Base"
Window {
    id: root
    visible: true
    width: 640*1.5
    height: 480*1.5
    title: qsTr("Save weight")
    color: "#32414b"
    property int nActive: 1

    Row {
        id: idRow
        spacing: 0
        height: 25
        BaseButtonHeader {
            text: "Home"
            height: 25
            active: nActive==1
            onClicked: {
                nActive = 1
                idLoader.source = "qrc:/qml/ScreenHome.qml"
                console.log("ScreenHome ", nActive)
            }
        }
        BaseButtonHeader {
            text: "Setting"
            height: 25
            active: nActive==2
            onClicked: {
                nActive = 2
                idLoader.source = "qrc:/qml/ScreenSetting.qml"
                console.log("ScreenSetting ", nActive)
            }
        }

        Component.onCompleted: {
            console.log("onCompleted ", nActive)
        }
    }
    Item {
        id: idContent
        anchors {
            top: idRow.bottom
            topMargin: -2
        }
        width: root.width
        height: root.height-idRow.height

        Loader {
            id: idLoader
            anchors.fill: parent
            source: "qrc:/qml/ScreenHome.qml"
        }
    }
}
