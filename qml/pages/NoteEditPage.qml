import QtQuick 2.6
import Sailfish.Silica 1.0
import Sailfish.Share 1.0
import "../components"

Page {
    id: editPage

    property string noteUuid: ""

    allowedOrientations: Orientation.All

    Settings { id: settings }

    // ---- Markdown helpers ----
    function wrapSelection(before, after, placeholder) {
        var text = editor.text
        var start = editor.selectionStart
        var end = editor.selectionEnd
        var mid = text.substring(start, end)
        if (mid.length === 0)
            mid = placeholder
        var newPos = start + before.length + mid.length
        editor.text = text.substring(0, start) + before + mid + after + text.substring(end)
        editor.cursorPosition = newPos
        editor.forceActiveFocus()
    }

    function prefixLine(prefix) {
        var text = editor.text
        var pos = editor.cursorPosition
        var lineStart = pos
        while (lineStart > 0 && text.charAt(lineStart - 1) !== "\n")
            lineStart--
        editor.text = text.substring(0, lineStart) + prefix + text.substring(lineStart)
        editor.cursorPosition = pos + prefix.length
        editor.forceActiveFocus()
    }

    function insertAtCursor(snippet) {
        var text = editor.text
        var pos = editor.cursorPosition
        editor.text = text.substring(0, pos) + snippet + text.substring(pos)
        editor.cursorPosition = pos + snippet.length
        editor.forceActiveFocus()
    }

    SilicaFlickable {
        id: flick
        anchors.fill: parent
        contentHeight: editor.height + 2 * Theme.paddingLarge

        PullDownMenu {
            MenuItem {
                text: qsTr("Preview")
                onClicked: {
                    noteStore.saveNote(editPage.noteUuid, editor.text)
                    pageStack.push(Qt.resolvedUrl("NotePreviewPage.qml"), { "noteUuid": editPage.noteUuid })
                }
            }
            MenuItem {
                text: settings.monoFont ? qsTr("Monospaced: on") : qsTr("Monospaced: off")
                onClicked: settings.monoFont = !settings.monoFont
            }
            MenuItem {
                text: noteStore.isPinned(editPage.noteUuid) ? qsTr("Unpin note") : qsTr("Pin note")
                onClicked: noteStore.setPinned(editPage.noteUuid, !noteStore.isPinned(editPage.noteUuid))
            }
            MenuItem {
                text: qsTr("Export .md")
                onClicked: shareFile(noteStore.exportNote(editPage.noteUuid, "md"), "text/markdown")
            }
            MenuItem {
                text: qsTr("Export .txt")
                onClicked: shareFile(noteStore.exportNote(editPage.noteUuid, "txt"), "text/plain")
            }
            MenuItem {
                text: qsTr("Export .html")
                onClicked: shareFile(noteStore.exportNote(editPage.noteUuid, "html"), "text/html")
            }
            MenuItem {
                text: qsTr("Delete")
                onClicked: remorse.execute(qsTr("Deleting"), function () {
                    noteStore.deleteNote(editPage.noteUuid)
                    pageStack.pop()
                })
            }
        }

        // Bear-style formatting, Sailfish-style: swipe up from the bottom edge
        PushUpMenu {
            MenuItem {
                text: qsTr("Bold")
                onClicked: wrapSelection("**", "**", qsTr("bold"))
            }
            MenuItem {
                text: qsTr("Italic")
                onClicked: wrapSelection("_", "_", qsTr("italic"))
            }
            MenuItem {
                text: qsTr("Heading 1")
                onClicked: prefixLine("# ")
            }
            MenuItem {
                text: qsTr("Heading 2")
                onClicked: prefixLine("## ")
            }
            MenuItem {
                text: qsTr("List item")
                onClicked: prefixLine("- ")
            }
            MenuItem {
                text: qsTr("Checkbox")
                onClicked: prefixLine("- [ ] ")
            }
            MenuItem {
                text: qsTr("Code")
                onClicked: wrapSelection("`", "`", qsTr("code"))
            }
            MenuItem {
                text: qsTr("Link")
                onClicked: wrapSelection("[", "](https://)", qsTr("label"))
            }
        }

        TextArea {
            id: editor
            width: parent.width
            y: Theme.paddingLarge
            focus: true
            height: Math.max(implicitHeight, flick.height - 2 * Theme.paddingLarge)
            font.family: settings.monoFont ? "monospace" : Theme.fontFamily
            font.pixelSize: Theme.fontSizeMedium
            color: Theme.primaryColor
            text: noteStore.noteText(editPage.noteUuid)
            wrapMode: TextEdit.Wrap

            onTextChanged: saveTimer.restart()
        }
    }

    Timer {
        id: saveTimer
        interval: 800
        onTriggered: noteStore.saveNote(editPage.noteUuid, editor.text)
    }

    RemorsePopup { id: remorse }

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
