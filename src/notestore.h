#ifndef NOTESTORE_H
#define NOTESTORE_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantMap>
#include <QDir>
#include <QMap>

class QFileSystemWatcher;
class QTimer;

/*
 * NoteStore owns the on-disk note collection.
 *
 * Layout: <rootDir>/<uuid>.md   (one plain Markdown file per note)
 *         <rootDir>/index.json (sidecar with per-note metadata: pinned, created)
 *
 * Root defaults to ~/.harbour-sealnotes/ so users own their data as plain files.
 * The store is unit-testable: pass an explicit rootDir (temp dir in tests).
 */
class NoteStore : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString rootDir READ rootDir CONSTANT)
    Q_PROPERTY(int count READ count NOTIFY notesChanged)

public:
    explicit NoteStore(QObject *parent = nullptr);
    explicit NoteStore(const QString &rootDir, QObject *parent = nullptr);

    QString rootDir() const;
    int count() const;

    Q_INVOKABLE QVariantMap createNote(const QString &text = QString());
    Q_INVOKABLE bool saveNote(const QString &uuid, const QString &text);
    Q_INVOKABLE QVariantMap getNote(const QString &uuid) const;
    Q_INVOKABLE QString noteText(const QString &uuid) const;
    Q_INVOKABLE QString noteFilePath(const QString &uuid) const;

    Q_INVOKABLE bool deleteNote(const QString &uuid);   // adds #trash tag
    Q_INVOKABLE bool restoreNote(const QString &uuid);  // removes #trash tag
    Q_INVOKABLE bool purgeNote(const QString &uuid);    // deletes the file for good

    Q_INVOKABLE bool setPinned(const QString &uuid, bool pinned);
    Q_INVOKABLE bool isPinned(const QString &uuid) const;

    Q_INVOKABLE bool toggleCheckbox(const QString &uuid, int checkboxIndex);

    Q_INVOKABLE QStringList allUuids() const;
    Q_INVOKABLE QVariantMap firstPinnedNote() const;
    Q_INVOKABLE QStringList tags() const;
    Q_INVOKABLE QStringList tagsInText(const QString &text) const;
    Q_INVOKABLE QString exportHtml(const QString &uuid) const;
    Q_INVOKABLE QString exportNote(const QString &uuid, const QString &format) const; // md|txt|html -> file path

signals:
    void notesChanged();

public slots:
    void reload();

private slots:
    void onDirectoryChanged(const QString &path);

private:
    void ensureDir();
    void loadIndex();
    void saveIndex();
    QVariantMap readNote(const QString &uuid) const;
    QVariantMap parseNote(const QString &uuid, const QString &text, const QFileInfo &fi) const;
    bool writeFile(const QString &uuid, const QString &text);
    static QString newUuid();

    QDir m_dir;
    QFileSystemWatcher *m_watcher;
    QTimer *m_reloadTimer;
    QVariantMap m_index;                    // uuid -> { "pinned": bool, "created": qint64 }
    mutable QMap<QString, QVariantMap> m_cache;
};

#endif // NOTESTORE_H
