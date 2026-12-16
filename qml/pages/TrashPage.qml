import QtQuick 2.6
import Sailfish.Silica 1.0

Page {
    id: trashPage
    allowedOrientations: Orientation.All

    Component.onCompleted: noteModel.showTrash = true
    Component.onDestruction: noteModel.showTrash = false

    SilicaListView {
        id: trashList
        anchors.fill: parent
        model: noteModel

        header: PageHeader {
            title: qsTr("Trash")
        }

        delegate: ListItem {
            id: trashItem
            contentHeight: Theme.itemSizeMedium

            ContextMenu {
                MenuItem {
                    text: qsTr("Restore")
                    onClicked: noteStore.restoreNote(model.uuid)
                }
                MenuItem {
                    text: qsTr("Delete forever")
                    onClicked: remorse.execute(trashItem, qsTr("Deleted forever"), function () {
                        noteStore.purgeNote(model.uuid)
                    })
                }
            }

            RemorseItem { id: remorse }

            onPressAndHold: openMenu()

            Label {
                anchors {
                    left: parent.left
                    leftMargin: Theme.horizontalPageMargin
                    right: parent.right
                    rightMargin: Theme.horizontalPageMargin
                    verticalCenter: parent.verticalCenter
                }
                truncationMode: TruncationMode.Fade
                text: model.title
                color: trashItem.highlighted ? Theme.highlightColor : Theme.primaryColor
            }
        }

        ViewPlaceholder {
            enabled: trashList.count === 0
            text: qsTr("Trash is empty")
        }

        VerticalScrollDecorator { }
    }
}
