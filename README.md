# Seal Notes

A beautiful, minimalist **Markdown note-taking app for Sailfish OS**, inspired by
[Bear](https://bear.app). Notes are stored as **plain `.md` files** in
`~/.harbour-sealnotes/` — one file per note, named by UUID. No cloud, no lock-in:
your data stays yours.

![icon](icons/128x128/harbour-sealnotes.png)

## Features

- Chronological note list (pinned first), with title, preview, date and inline tags
- Persistent search field filtering title + full text
- Markdown editor with live inline formatting (headings, **bold**, *italic*, `code`,
  ~~strike~~, `- [ ]` checkboxes, code blocks, blockquotes) and a monospaced-font toggle
- Swipe between **Edit** and **Preview**; checkboxes are tappable in the preview
- Bear-style inline tags: `#tag` and `#nested/tag` live in the note body; sidebar with
  counts and nesting; tap a tag to filter
- `#trash` tag moves a note to the trash; trash is viewable and restorable
- Pin notes to the top via long-press; pinned note shown on the app cover
- Share/export a note as `.md`, `.txt` or `.html` through the Sailfish share sheet
- Sailfish conventions: pulley menus, remorse items on delete, cover action for quick
  new note

## Requirements

- Sailfish OS 5.x device with **Developer Mode** enabled
- [Sailfish SDK](https://docs.sailfishos.org/develop/sdk/) installed on your build machine
- Qt 5 / Silica (`sailfishsilica-qt5`), C++11

## Build

### From the Sailfish SDK (Qt Creator)

1. Open the project directory in Qt Creator (Sailfish SDK kit selected).
2. Build (hammer icon). The SDK produces an RPM under `rpm/`.

### From the command line

```sh
sfdk config                 # pick a SailfishOS-5.x target once
sfdk build                  # wraps mb2: qmake + make + rpmbuild
# resulting RPM: rpm/RPMS/<arch>/harbour-sealnotes-0.1.0-1.<arch>.rpm
```

### Run the unit tests

```sh
cd tests
sfdk build                  # or: mb2 -t SailfishOS-5.x-aarch64 -builddir build-tests
# on the device/emulator target:
sfdk run tests/tst_notestore   # or copy the binary and run it on the device
```

The `NoteStore` tests run against a temporary directory, so they never touch real notes.

## Install on the device

Copy the RPM to the phone and install it:

```sh
scp rpm/RPMS/<arch>/harbour-sealnotes-0.1.0-1.<arch>.rpm jolla@192.168.2.14:
ssh jolla@192.168.2.14
devel-su pkcon install-local harbour-sealnotes-0.1.0-1.<arch>.rpm
```

(`pkcon install` works the same once the package is in a local repo; Harbour store
submission uses the same RPM.)

Launch **Seal Notes** from the app grid.

## Usage

- **Pull down** on the note list → *New note*, *Tags*, *Trash*, *Settings*; the search
  field lives in the pulley area and filters as you type.
- **Swipe left/right** in a note to switch between edit and preview.
- **Long-press** a note → pin, share or delete (with remorse).
- **Type `#`** in a note to add a tag, e.g. `#work/projects`.
- Notes containing `#trash` appear in the **Trash** page; restore or delete forever.

## Project layout

See [ARCHITECTURE.md](ARCHITECTURE.md) for where each feature lives in the code.

## License

MIT
