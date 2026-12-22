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
        var start = editor.selectionStart
        var end = editor.selectionEnd
        var mid = editor.selectedText.length > 0 ? editor.selectedText : placeholder
        if (start !== end)
            editor.remove(start, end)
        editor.insert(start, before + mid + after)
        editor.cursorPosition = start + before.length + mid.length
        editor.forceActiveFocus()
    }

    function prefixLine(prefix) {
        var pos = editor.cursorPosition
        var lineStart = pos
        while (lineStart > 0 && editor.text.charAt(lineStart - 1) !== "\n")
            lineStart--
        editor.insert(lineStart, prefix)
        editor.cursorPosition = pos + prefix.length
        editor.forceActiveFocus()
    }

    function insertAtCursor(snippet) {
        var pos = editor.cursorPosition
        editor.insert(pos, snippet)
        editor.cursorPosition = pos + snippet.length
        editor.forceActiveFocus()
    }

    SilicaFlickable {
        id: flick
        anchors.fill: parent
        anchors.topMargin: formatBar.height + Theme.paddingSmall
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

        // Live-rendered styling layer behind the transparent editor
        Text {
            visible: settings.liveStyling
            y: editor.y
            x: Theme.horizontalPageMargin
            width: parent.width - 2 * Theme.horizontalPageMargin
            textFormat: Text.RichText
            wrapMode: Text.Wrap
            font.family: editor.font.family
            font.pixelSize: editor.font.pixelSize
            color: Theme.primaryColor
            text: markdown.toHtml(editor.text)
        }

        TextArea {
            id: editor
            width: parent.width
            y: Theme.paddingLarge
            focus: true
            height: Math.max(implicitHeight, flick.height - 2 * Theme.paddingLarge)
            color: settings.liveStyling ? "transparent" : Theme.primaryColor
            font.family: settings.monoFont ? "monospace" : Theme.fontFamily
            font.pixelSize: Theme.fontSizeMedium
            text: noteStore.noteText(editPage.noteUuid)
            wrapMode: TextEdit.Wrap

            onTextChanged: saveTimer.restart()
        }
    }

    // ---- Bear-style format toolbar ----
    Row {
        id: formatBar
        anchors.top: parent.top
        anchors.topMargin: Theme.paddingSmall
        anchors.horizontalCenter: parent.horizontalCenter
        spacing: Theme.paddingSmall

        FormatButton { label: "B"; hint: qsTr("Bold"); onClicked: wrapSelection("**", "**", qsTr("bold")) }
        FormatButton { label: "I"; hint: qsTr("Italic"); onClicked: wrapSelection("_", "_", qsTr("italic")) }
        FormatButton { label: "H1"; hint: qsTr("Heading 1"); onClicked: prefixLine("# ") }
        FormatButton { label: "H2"; hint: qsTr("Heading 2"); onClicked: prefixLine("## ") }
        FormatButton { label: "*"; hint: qsTr("List"); onClicked: prefixLine("- ") }
        FormatButton { label: "[ ]"; hint: qsTr("Checkbox"); onClicked: prefixLine("- [ ] ") }
        FormatButton { label: "<>"; hint: qsTr("Code"); onClicked: wrapSelection("`", "`", qsTr("code")) }
        FormatButton { label: qsTr("link"); hint: qsTr("Link"); onClicked: wrapSelection("[", "](https://)", qsTr("label")) }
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
