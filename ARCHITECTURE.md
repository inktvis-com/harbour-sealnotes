# Seal Notes — Architecture

Sailfish OS 5.x app: **C++ backend** (Qt 5 core, no extra dependencies) exposed to a
**QML/Silica frontend** via context properties.

```
harbour-sealnotes/
├── harbour-sealnotes.pro      qmake project (CONFIG += sailfishapp)
├── harbour-sealnotes.desktop  app entry
├── rpm/                       RPM spec + SDK yaml for Harbour builds
├── icons/{86x86,108x108,128x128}/harbour-sealnotes.png   (tools/make_icons.py)
├── qml/
│   ├── harbour-sealnotes.qml  ApplicationWindow: initialPage + cover
│   ├── cover/CoverPage.qml    pinned note + quick "new note" cover action
│   └── pages/
│       ├── NotesListPage.qml  note list, pulley search, context menu (pin/share/delete)
│       ├── NoteEditPage.qml   swipeable Edit/Preview pager, autosave, pulley actions
│       ├── NotePreviewPage.qml rich-text preview; tappable checkboxes
│       ├── TagSidebarPage.qml tag tree with counts; tap to filter list
│       ├── TrashPage.qml      #trash view: restore / delete forever
│       └── SettingsPage.qml   mono font, theme picker (phase-2 stub), storage info
├── src/
│   ├── main.cpp               wires models to QML context, loads main QML
│   ├── notestore.{h,cpp}      persistence: ~/.harbour-sealnotes/<uuid>.md + index.json
│   ├── notemodel.{h,cpp}      QAbstractListModel: filter/sort/pin/trash for the list
│   ├── tagmodel.{h,cpp}        QAbstractListModel: nested tag tree with counts
│   └── markdownparser.{h,cpp} dependency-free Markdown→HTML (inline + block)
└── tests/tst_notestore.cpp    QtTest unit tests for NoteStore + MarkdownParser
```

## Where each feature lives

| Feature | Code |
|---|---|
| Note list (pinned first, recent first) | `NoteModel::refresh()` sort; `NotesListPage.qml` |
| Search title + full text | `NoteModel::matches()`; `SearchField` in `NotesListPage` pulley |
| Editor with live inline formatting | `NoteEditPage.qml` overlay (`markdown.toHtml` behind transparent `TextArea` + manual caret); monospaced toggle in pulley + `SettingsPage` |
| Edit/Preview swipe | `SilicaFlickable` with `snapMode: SnapOneItem` in `NoteEditPage.qml` |
| Markdown preview + tappable checkboxes | `MarkdownParser::toHtmlStatic()` emits `sealnotes://checkbox/N` links; `NotePreviewPage.qml` `onLinkActivated` → `NoteStore::toggleCheckbox()` |
| Inline `#tags`, `#nested/tags` | `NoteStore::tagsInText()` (line-based, skips code fences and headings) |
| Tag sidebar with counts/indentation | `TagModel::refresh()`; `TagSidebarPage.qml` |
| `#trash` + TrashPage (restore/purge) | `NoteStore::deleteNote/restoreNote/purgeNote`; `TrashPage.qml` |
| Plain-file persistence in `~/.harbour-sealnotes/` | `NoteStore` (one `<uuid>.md` per note, atomic write via tmp+rename); pin/created metadata in `index.json` sidecar; `QFileSystemWatcher` + debounce reload for external edits |
| Pin notes | `NoteStore::setPinned()`; long-press `ContextMenu` in `NotesListPage` |
| Share/export .md/.txt/.html | `NoteStore::exportNote()` writes to `~/Documents/sealnotes-export/`; `Sailfish.Share` `ShareAction` in list context menu and editor menu |
| Cover page | `CoverPage.qml` shows `NoteStore::firstPinnedNote()` + cover action creating a note |
| Remorse on delete | `RemorseItem`/`RemorsePopup` in list, editor and trash |

## Design notes

- **Parsing is separated from UI**: `MarkdownParser` is a pure function (`toHtmlStatic`),
  so it is unit-testable and swappable (e.g. for cmark) later. The editor highlight layer
  reuses the same renderer, so edit and preview can never disagree.
- **Unit-testable store**: `NoteStore` takes an explicit root directory, so
  `tests/tst_notestore.cpp` runs against a `QTemporaryDir`.
- **Phase-2 stubs (TODOs)**: light/sepia themes (`SettingsPage`), tag autocomplete while
  typing `#` (hook point: `NoteStore::tagsInText` + `TagModel`), Nextcloud/WebDAV sync
  (natural seam: `NoteStore` already owns all I/O). Mermaid/math intentionally skipped;
  `MarkdownParser` is the single place to extend.
- **Known limitation**: the editor highlight overlay aligns fonts/wrap between the
  `Text` and `TextArea` layers; if a future Silica version changes TextArea metrics,
  the plain editor remains fully usable (preview still shows formatting).
