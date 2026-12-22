import QtQuick 2.6
import Sailfish.Silica 1.0
import Sailfish.Share 1.0
import Qt.labs.settings 1.0

Page {
    id: editPage

    property string noteUuid: ""

    allowedOrientations: Orientation.All

    Settings {
        id: settings
        property bool monoFont: false
        property string theme: "dark" // TODO phase 2: light / sepia themes
    }

    SilicaFlickable {
        id: pager
        anchors.fill: parent
        contentWidth: width * 2
        flickableDirection: Flickable.HorizontalFlick
        interactive: true

        // SilicaFlickable (Qt 5.6 Flickable) has no snapMode; snap to the nearest pane manually.
        onMovementEnded: {
            snapAnim.to = Math.round(contentX / width) * width
            snapAnim.restart()
        }

        NumberAnimation {
            id: snapAnim
            target: pager
            property: "contentX"
            duration: 200
            easing.type: Easing.OutQuad
        }

        // ---- Edit pane ----
        Item {
            id: editPane
            width: pager.width
            height: pager.height

            Text {
                id: highlightLayer
                anchors.fill: parent
                anchors.margins: Theme.horizontalPageMargin
                textFormat: Text.RichText
                wrapMode: Text.Wrap
                font.family: settings.monoFont ? "monospace" : Theme.fontFamily
                font.pixelSize: Theme.fontSizeMedium
                color: Theme.primaryColor
                text: markdown.toHtml(editor.text)
                visible: editor.text.length > 0
            }

            TextArea {
                id: editor
                anchors.fill: parent
                focus: true
                font.family: settings.monoFont ? "monospace" : Theme.fontFamily
                font.pixelSize: Theme.fontSizeMedium
                color: "transparent"
                selectionColor: Theme.rgba(Theme.highlightBackgroundColor, 0.35)
                text: noteStore.noteText(editPage.noteUuid)
                wrapMode: TextEdit.Wrap

                onTextChanged: saveTimer.restart()
            }

            Rectangle {
                id: caret
                width: 2
                color: Theme.highlightColor
                visible: editor.focus && editor.cursorVisible !== false
                x: editor.cursorRectangle.x - 1
                y: editor.cursorRectangle.y
                height: editor.cursorRectangle.height
            }

            Timer {
                id: saveTimer
                interval: 800
                onTriggered: noteStore.saveNote(editPage.noteUuid, editor.text)
            }
        }

        // ---- Preview pane ----
        NotePreviewPage {
            id: previewPane
            width: pager.width
            height: pager.height
            x: pager.width
            noteUuid: editPage.noteUuid
        }
    }

    PullDownMenu {
        MenuItem {
            text: settings.monoFont ? qsTr("Monospaced: on") : qsTr("Monospaced: off")
            onClicked: settings.monoFont = !settings.monoFont
        }
        MenuItem {
            text: qsTr("Share / export")
            onClicked: exportMenu.open = true
        }
        MenuItem {
            text: noteStore.isPinned(editPage.noteUuid) ? qsTr("Unpin note") : qsTr("Pin note")
            onClicked: noteStore.setPinned(editPage.noteUuid, !noteStore.isPinned(editPage.noteUuid))
        }
        MenuItem {
            text: qsTr("Delete")
            onClicked: remorse.execute(qsTr("Deleting"), function () {
                noteStore.deleteNote(editPage.noteUuid)
                pageStack.pop()
            })
        }
    }

    RemorsePopup { id: remorse }

    ContextMenu {
        id: exportMenu
        MenuItem {
            text: qsTr("Markdown (.md)")
            onClicked: shareFile(noteStore.exportNote(editPage.noteUuid, "md"), "text/markdown")
        }
        MenuItem {
            text: qsTr("Plain text (.txt)")
            onClicked: shareFile(noteStore.exportNote(editPage.noteUuid, "txt"), "text/plain")
        }
        MenuItem {
            text: qsTr("HTML (.html)")
            onClicked: shareFile(noteStore.exportNote(editPage.noteUuid, "html"), "text/html")
        }
    }

    function shareFile(path, mime) {
        if (path === "")
            return
        shareHelper.mimeType = mime
        shareHelper.resources = [ "file://" + path ]
        shareHelper.trigger()
    }

    ShareAction {
        id: shareHelper
        mimeType: "text/markdown"
        resources: []
    }

    Component.onDestruction: noteStore.saveNote(editPage.noteUuid, editor.text)
}
