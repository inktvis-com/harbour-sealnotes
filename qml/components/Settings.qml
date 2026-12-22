import QtQuick 2.6
import QtQuick.LocalStorage 2.0 as LS

// Drop-in replacement for Qt.labs.settings (not installed on SFOS 5.1)
QtObject {
    id: root

    property bool monoFont: _read("monoFont", false)
    property string theme: _read("theme", "dark")
    property bool liveStyling: _read("liveStyling", true)

    onMonoFontChanged: _write("monoFont", monoFont)
    onThemeChanged: _write("theme", theme)
    onLiveStylingChanged: _write("liveStyling", liveStyling)

    function _db() {
        try {
            return LS.openDatabaseSync("sealnotes", "1.0", "Seal Notes settings", 4096)
        } catch (e) {
            return null
        }
    }

    function _ensure(tx) {
        tx.executeSql("CREATE TABLE IF NOT EXISTS settings (key TEXT UNIQUE, value TEXT)")
    }

    function _read(key, def) {
        var db = _db()
        if (!db) return def
        var val = def
        db.readTransaction(function (tx) {
            _ensure(tx)
            var res = tx.executeSql("SELECT value FROM settings WHERE key = ?", [key])
            if (res.rows.length > 0) {
                try { val = JSON.parse(res.rows.item(0).value) }
                catch (e) { val = res.rows.item(0).value }
            }
        })
        return val
    }

    function _write(key, val) {
        var db = _db()
        if (!db) return
        db.transaction(function (tx) {
            _ensure(tx)
            tx.executeSql("INSERT OR REPLACE INTO settings (key, value) VALUES (?, ?)", [key, JSON.stringify(val)])
        })
    }
}
