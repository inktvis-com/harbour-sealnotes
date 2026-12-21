import QtQuick 2.6
import Sailfish.Silica 1.0

CoverBackground {
    id: cover

    property var pinned: noteStore.firstPinnedNote()

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: column.height

        Column {
            id: column
            width: parent.width
            spacing: Theme.paddingMedium

            Label {
                width: parent.width
                horizontalAlignment: Text.AlignHCenter
                font.pixelSize: Theme.fontSizeLarge
                color: Theme.highlightColor
                text: "Seal Notes"
            }

            Label {
                width: parent.width - 2 * Theme.horizontalPageMargin
                x: Theme.horizontalPageMargin
                truncationMode: TruncationMode.Fade
                font.bold: true
                color: Theme.highlightColor
                text: cover.pinned && cover.pinned.title ? cover.pinned.title : qsTr("No pinned note")
            }

            Label {
                width: parent.width - 2 * Theme.horizontalPageMargin
                x: Theme.horizontalPageMargin
                wrapMode: Text.Wrap
                maximumLineCount: 6
                truncationMode: TruncationMode.Fade
                font.pixelSize: Theme.fontSizeSmall
                color: Theme.secondaryColor
                text: cover.pinned && cover.pinned.preview ? cover.pinned.preview : ""
            }
        }
    }

    CoverActionList {
        id: coverAction

        CoverAction {
            icon.source: "image://theme/icon-cover-new"
            onTriggered: noteStore.createNote("")
        }
    }
}
