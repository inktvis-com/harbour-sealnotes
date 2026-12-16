import QtQuick 2.6
import Sailfish.Silica 1.0
import Qt.labs.settings 1.0

Page {
    id: settingsPage
    allowedOrientations: Orientation.All

    Settings {
        id: settings
        property bool monoFont: false
        property string theme: "dark"
    }

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: column.height

        PullDownMenu {
            MenuItem {
                text: qsTr("About")
                onClicked: pageStack.push(aboutDialog)
            }
        }

        Column {
            id: column
            width: parent.width
            spacing: Theme.paddingLarge

            PageHeader { title: qsTr("Settings") }

            TextSwitch {
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                text: qsTr("Monospaced editor font")
                checked: settings.monoFont
                onClicked: settings.monoFont = checked
            }

            ComboBox {
                id: themeBox
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                label: qsTr("Theme")
                // TODO phase 2: wire light/sepia palettes into Theme colors
                currentIndex: settings.theme === "dark" ? 0 : settings.theme === "light" ? 1 : 2
                menu: ContextMenu {
                    MenuItem { text: qsTr("Dark (default)") }
                    MenuItem { text: qsTr("Light") }
                    MenuItem { text: qsTr("Sepia") }
                }
                onCurrentIndexChanged: {
                    settings.theme = currentIndex === 0 ? "dark" : currentIndex === 1 ? "light" : "sepia"
                }
            }

            SectionHeader { text: qsTr("Storage") }

            Label {
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                wrapMode: Text.Wrap
                font.pixelSize: Theme.fontSizeSmall
                color: Theme.secondaryColor
                text: qsTr("Notes are plain Markdown files in %1 — no cloud, you own your data.").arg(noteStore.rootDir)
            }

            SectionHeader { text: qsTr("Planned") }

            Label {
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                wrapMode: Text.Wrap
                font.pixelSize: Theme.fontSizeSmall
                color: Theme.secondaryColor
                // TODO phase 2: tag autocomplete, Nextcloud/WebDAV sync
                text: qsTr("Tag autocomplete while typing, Nextcloud (WebDAV) sync.")
            }
        }

        VerticalScrollDecorator { }
    }

    Component {
        id: aboutDialog
        Dialog {
            allowedOrientations: Orientation.All
            Column {
                width: parent.width
                spacing: Theme.paddingMedium
                DialogHeader { title: qsTr("Seal Notes") }
                Label {
                    x: Theme.horizontalPageMargin
                    width: parent.width - 2 * Theme.horizontalPageMargin
                    wrapMode: Text.Wrap
                    font.pixelSize: Theme.fontSizeSmall
                    text: qsTr("Bear-like Markdown notes for Sailfish OS. Version 0.1.0. MIT licensed.")
                }
            }
        }
    }
}
