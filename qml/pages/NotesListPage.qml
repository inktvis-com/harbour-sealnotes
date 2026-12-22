import QtQuick 2.6
import Sailfish.Silica 1.0
import Sailfish.Share 1.0

Page {
    id: notesPage

    property string filterTag: ""

    allowedOrientations: Orientation.All

    onFilterTagChanged: noteModel.filterTag = filterTag
    Component.onCompleted: noteModel.showTrash = false

    SilicaListView {
        id: listView
        anchors.fill: parent
        model: noteModel
        cacheBuffer: Screen.height

        header: Column {
            width: listView.width

            PageHeader {
                title: notesPage.filterTag !== ""
                       ? "#" + notesPage.filterTag
                       : qsTr("Seal Notes")
            }

            SearchField {
                id: searchField
                width: parent.width
                placeholderText: qsTr("Search notes")
                onTextChanged: noteModel.searchText = text.toLowerCase()
            }

            Button {
                visible: notesPage.filterTag !== ""
                anchors.horizontalCenter: parent.horizontalCenter
                text: qsTr("Clear tag filter")
                onClicked: notesPage.filterTag = ""
            }
        }

        PullDownMenu {
            MenuItem {
                text: qsTr("New note")
                onClicked: {
                    var note = noteStore.createNote("")
                    pageStack.push(Qt.resolvedUrl("NoteEditPage.qml"), { "noteUuid": note.uuid })
                }
            }
            MenuItem {
                text: qsTr("Tags")
                onClicked: pageStack.push(Qt.resolvedUrl("TagSidebarPage.qml"))
            }
            MenuItem {
                text: qsTr("Trash")
                onClicked: pageStack.push(Qt.resolvedUrl("TrashPage.qml"))
            }
            MenuItem {
                text: qsTr("Settings")
                onClicked: pageStack.push(Qt.resolvedUrl("SettingsPage.qml"))
            }
        }

        delegate: ListItem {
            id: listItem
            property var noteTags: model.tags !== undefined ? model.tags : []
            contentHeight: noteRow.height + Theme.paddingMedium

            onClicked: pageStack.push(Qt.resolvedUrl("NoteEditPage.qml"), { "noteUuid": model.uuid })

            onPressAndHold: openMenu()

            ContextMenu {
                id: contextMenu
                MenuItem {
                    text: model.pinned ? qsTr("Unpin note") : qsTr("Pin note")
                    onClicked: noteStore.setPinned(model.uuid, !model.pinned)
                }
                MenuItem {
                    text: qsTr("Share as Markdown")
                    onClicked: shareMd.trigger()
                }
                MenuItem {
                    text: qsTr("Delete")
                    onClicked: remorse.execute(listItem, qsTr("Deleting"), function () {
                        noteStore.deleteNote(model.uuid)
                    })
                }
            }

            RemorseItem { id: remorse }

            ShareAction {
                id: shareMd
                mimeType: "text/markdown"
                resources: [ "file://" + noteStore.noteFilePath(model.uuid) ]
            }

            Row {
                id: noteRow
                anchors {
                    left: parent.left
                    leftMargin: Theme.horizontalPageMargin
                    right: parent.right
                    rightMargin: Theme.horizontalPageMargin
                    top: parent.top
                    topMargin: Theme.paddingMedium
                }
                spacing: Theme.paddingMedium

                Image {
                    visible: model.pinned
                    anchors.verticalCenter: parent.verticalCenter
                    source: "image://theme/icon-m-favorite-selected"
                    height: Theme.fontSizeMedium
                    width: height
                }

                Column {
                    width: parent.width - (model.pinned ? Theme.fontSizeMedium + Theme.paddingMedium : 0)
                    spacing: 2

                    Label {
                        width: parent.width
                        truncationMode: TruncationMode.Fade
                        text: model.title
                        color: listItem.highlighted ? Theme.highlightColor : Theme.primaryColor
                    }
                    Label {
                        width: parent.width
                        truncationMode: TruncationMode.Fade
                        text: model.preview
                        font.pixelSize: Theme.fontSizeSmall
                        color: listItem.highlighted ? Theme.secondaryHighlightColor : Theme.secondaryColor
                    }
                    Row {
                        spacing: Theme.paddingSmall
                        Repeater {
                            model: listItem.noteTags
                            delegate: Label {
                                text: "#" + modelData
                                font.pixelSize: Theme.fontSizeSmall
                                color: Theme.highlightColor
                            }
                        }
                        Label {
                            text: Qt.formatDateTime(new Date(model.modified), Qt.SystemLocaleShortDate)
                            font.pixelSize: Theme.fontSizeSmall
                            color: Theme.secondaryColor
                        }
                    }
                }
            }
        }

        ViewPlaceholder {
            enabled: listView.count === 0
            text: notesPage.filterTag !== "" ? qsTr("No notes with this tag")
                                              : qsTr("No notes yet")
            hintText: qsTr("Pull down to create one")
        }

        VerticalScrollDecorator { }
    }
}
