import QtQuick
import QtQuick.Controls

ApplicationWindow {
    visible: true
    width: 800
    height: 480
    title: "stompd"

    Row {
        height: 100
    }

    Column {
        anchors.centerIn: parent
        spacing: 32

        Label {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "stompd"
            font.pixelSize: 48
        }

        Button {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "Exit UI"
            font.pixelSize: 24
            onClicked: Qt.quit()
        }
    }
}
