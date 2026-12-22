import QtQuick 2.6
import Sailfish.Silica 1.0

// Read-only Markdown preview page
Page {
    id: preview

    property string noteUuid: ""

    allowedOrientations: Orientation.All

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: column.height + 2 * Theme.paddingLarge

        Column {
            id: column
            width: parent.width
            spacing: 0

            PageHeader {
                title: qsTr("Preview")
            }

            Text {
                id: previewText
                width: parent.width - 2 * Theme.horizontalPageMargin
                x: Theme.horizontalPageMargin
                textFormat: Text.RichText
                wrapMode: Text.Wrap
                font.pixelSize: Theme.fontSizeMedium
                color: Theme.primaryColor
                text: markdown.toHtml(noteStore.noteText(preview.noteUuid))
                onLinkActivated: {
                    // tappable checkboxes: sealnotes://checkbox/<index>
                    if (link.indexOf("sealnotes://checkbox/") === 0) {
                        var idx = parseInt(link.substring("sealnotes://checkbox/".length))
                        noteStore.toggleCheckbox(preview.noteUuid, idx)
                    } else {
                        Qt.openUrlExternally(link)
                    }
                }
            }
        }

        VerticalScrollDecorator { }
    }
}
