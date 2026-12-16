import QtQuick 2.6
import Sailfish.Silica 1.0

Page {
    id: tagPage
    allowedOrientations: Orientation.All

    SilicaListView {
        id: tagList
        anchors.fill: parent
        model: tagModel

        header: PageHeader {
            title: qsTr("Tags")
        }

        delegate: ListItem {
            contentHeight: Theme.itemSizeSmall

            onClicked: {
                var listPage = pageStack.previousPage()
                if (listPage && listPage.filterTag !== undefined)
                    listPage.filterTag = model.tagName
                pageStack.navigateBack()
            }

            Label {
                x: Theme.horizontalPageMargin + model.depth * Theme.paddingLarge * 2
                anchors.verticalCenter: parent.verticalCenter
                text: "#" + model.tagLabel
                color: tagList.currentIndex === index && tagMouse.pressed
                       ? Theme.highlightColor : Theme.primaryColor
            }
            Label {
                anchors.right: parent.right
                anchors.rightMargin: Theme.horizontalPageMargin
                anchors.verticalCenter: parent.verticalCenter
                text: model.tagCount
                color: Theme.secondaryColor
                font.pixelSize: Theme.fontSizeSmall
            }
        }

        ViewPlaceholder {
            enabled: tagList.count === 0
            text: qsTr("No tags yet")
            hintText: qsTr("Add #tags inside your notes")
        }

        VerticalScrollDecorator { }
    }
}
