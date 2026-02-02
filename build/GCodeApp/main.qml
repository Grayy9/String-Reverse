import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs

ApplicationWindow {
    width: 1200; height: 800; visible: true
    title: "圆柱体反算与渲染系统 (Basic Style Enabled)"

    FileDialog {
        id: fileDialog
        onAccepted: bridge.setFilePath(selectedFile)
    }

    ColumnLayout {
        anchors.fill: parent; spacing: 0

        Rectangle {
            Layout.fillWidth: true; height: 110; color: "white"
            RowLayout {
                anchors.fill: parent; anchors.margins: 25; spacing: 40
                
                Button {
                    id: btn1; text: "读取文件"
                    implicitWidth: 160; implicitHeight: 60
                    contentItem: Text { text: btn1.text; color: "black"; font.pixelSize: 20; font.bold: true; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter }
                    background: Rectangle { color: "white"; border.color: "black"; border.width: 2; radius: 4 }
                    onClicked: fileDialog.open()
                }

                Button {
                    id: btn2; text: "开始反算"
                    implicitWidth: 160; implicitHeight: 60
                    contentItem: Text { text: btn2.text; color: "black"; font.pixelSize: 20; font.bold: true; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter }
                    background: Rectangle { color: "white"; border.color: "black"; border.width: 2; radius: 4 }
                    onClicked: bridge.startCalculation()
                }
                Item { Layout.fillWidth: true }
            }
        }

        WorkpieceView {
            Layout.fillWidth: true; Layout.fillHeight: true
            pathData: bridge.workPath
        }
    }
}