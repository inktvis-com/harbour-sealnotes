import QtQuick 2.6
import Sailfish.Silica 1.0

import "pages"
import "cover"

ApplicationWindow {
    id: appWindow
    initialPage: Component { NotesListPage { } }
    cover: Component { CoverPage { } }
    allowedOrientations: Orientation.All
}
