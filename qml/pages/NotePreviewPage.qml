import QtQuick 2.6
import Sailfish.Silica 1.0

// Read-only Markdown preview, used as the swipeable pane of NoteEditPage.
SilicaFlickable {
    id: preview

    property string noteUuid: ""

    contentHeight: previewText.height + 2 * Theme.paddingLarge

    Text {
        id: previewText
        width: parent.width - 2 * Theme.horizontalPageMargin
        x: Theme.horizontalPageMargin
        y: Theme.paddingLarge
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

    VerticalScrollDecorator { }
}
