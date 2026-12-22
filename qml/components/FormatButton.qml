import QtQuick 2.6
import Sailfish.Silica 1.0

MouseArea {
    id: btn

    property string label: ""
    property string hint: ""

    signal activate()

    width: Theme.fontSizeLarge * 2.2
    height: width

    onClicked: btn.activate()
    onPressAndHold: btn.activate()

    Rectangle {
        anchors.fill: parent
        radius: Theme.paddingSmall
        color: btn.pressed
               ? Theme.rgba(Theme.highlightBackgroundColor, 0.5)
               : Theme.rgba(Theme.secondaryColor, 0.15)
    }

    Label {
        anchors.centerIn: parent
        text: btn.label
        font.pixelSize: Theme.fontSizeMedium
        font.bold: true
        color: btn.pressed ? Theme.highlightColor : Theme.primaryColor
    }
}
