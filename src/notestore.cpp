#include "notestore.h"
#include "markdownparser.h"

#include <QFile>
#include <QFileInfo>
#include <QFileSystemWatcher>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QTextStream>
#include <QTimer>
#include <QUuid>
#include <QStandardPaths>
#include <QDateTime>
#include <QDebug>

static const char *INDEX_FILE = "index.json";
static const char *TRASH_TAG = "trash";

NoteStore::NoteStore(QObject *parent)
    : NoteStore(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
                    + QStringLiteral("/notes"), parent)
{
}

NoteStore::NoteStore(const QString &rootDir, QObject *parent)
    : QObject(parent),
      m_dir(rootDir),
      m_watcher(new QFileSystemWatcher(this)),
      m_reloadTimer(new QTimer(this))
{
    m_reloadTimer->setSingleShot(true);
    m_reloadTimer->setInterval(300);
    connect(m_reloadTimer, &QTimer::timeout, this, &NoteStore::reload);
    ensureDir();
    loadIndex();
    connect(m_watcher, &QFileSystemWatcher::directoryChanged,
            this, &NoteStore::onDirectoryChanged);
    m_watcher->addPath(m_dir.absolutePath());
    reload();
}

QString NoteStore::rootDir() const
{
    return m_dir.absolutePath();
}

int NoteStore::count() const
{
    return m_cache.size();
}

void NoteStore::ensureDir()
{
    if (!m_dir.exists())
        m_dir.mkpath(m_dir.absolutePath());
}

void NoteStore::loadIndex()
{
    m_index.clear();
    QFile f(m_dir.absoluteFilePath(QLatin1String(INDEX_FILE)));
    if (f.open(QIODevice::ReadOnly)) {
        QJsonDocument doc = QJsonDocument::fromJson(f.readAll());
        if (doc.isObject())
            m_index = doc.object().toVariantMap();
    }
}

void NoteStore::saveIndex()
{
    QFile f(m_dir.absoluteFilePath(QLatin1String(INDEX_FILE)));
    if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        QJsonObject obj = QJsonObject::fromVariantMap(m_index);
        f.write(QJsonDocument(obj).toJson(QJsonDocument::Compact));
    }
}

QString NoteStore::newUuid()
{
    // QUuid::WithoutBraces is unavailable in Sailfish OS Qt 5.6
    QString s = QUuid::createUuid().toString();
    return s.mid(1, s.length() - 2);
}

void NoteStore::onDirectoryChanged(const QString &)
{
    m_reloadTimer->start();
}

void NoteStore::reload()
{
    m_cache.clear();
    const QFileInfoList files = m_dir.entryInfoList(QStringList() << QStringLiteral("*.md"),
                                                   QDir::Files, QDir::Name);
    for (const QFileInfo &fi : files) {
        QString uuid = fi.completeBaseName();
        m_cache.insert(uuid, readNote(uuid));
    }
    emit notesChanged();
}

QVariantMap NoteStore::readNote(const QString &uuid) const
{
    QFile f(noteFilePath(uuid));
    QString text;
    if (f.open(QIODevice::ReadOnly | QIODevice::Text))
        text = QString::fromUtf8(f.readAll());
    QFileInfo fi(f);
    return parseNote(uuid, text, fi);
}

QVariantMap NoteStore::parseNote(const QString &uuid, const QString &text, const QFileInfo &fi) const
{
    QVariantMap note;
    note[QStringLiteral("uuid")] = uuid;
    note[QStringLiteral("text")] = text;
    note[QStringLiteral("filePath")] = fi.absoluteFilePath();
    note[QStringLiteral("modified")] = fi.lastModified().toMSecsSinceEpoch();

    QString title;
    QString preview;
    const QStringList lines = text.split(QLatin1Char('\n'));
    bool inFence = false;
    for (const QString &raw : lines) {
        QString line = raw.trimmed();
        if (line.startsWith(QStringLiteral("```")))
            inFence = !inFence;
        if (inFence)
            continue;
        if (title.isEmpty() && line.startsWith(QLatin1Char('#')) && line.size() > 1
                && line.at(1) == QLatin1Char(' ')) {
            title = line.mid(1).trimmed();
            continue;
        }
        if (line.isEmpty())
            continue;
        if (title.isEmpty())
            title = line;
        if (preview.isEmpty() && !line.startsWith(QLatin1Char('#')))
            preview = line;
        if (!title.isEmpty() && !preview.isEmpty())
            break;
    }
    if (title.isEmpty())
        title = tr("New note");
    if (preview.isEmpty())
        preview = title;
    note[QStringLiteral("title")] = title;
    note[QStringLiteral("preview")] = preview;
    note[QStringLiteral("tags")] = tagsInText(text);
    note[QStringLiteral("trashed")] = tagsInText(text).contains(QLatin1String(TRASH_TAG));
    QVariantMap meta = m_index.value(uuid).toMap();
    note[QStringLiteral("pinned")] = meta.value(QStringLiteral("pinned"), false).toBool();
    note[QStringLiteral("created")] = meta.value(QStringLiteral("created"),
                                                   fi.created().toMSecsSinceEpoch()).toLongLong();
    return note;
}

QString NoteStore::noteFilePath(const QString &uuid) const
{
    return m_dir.absoluteFilePath(uuid + QStringLiteral(".md"));
}

QVariantMap NoteStore::createNote(const QString &text)
{
    QString uuid = newUuid();
    QString body = text.isEmpty() ? QStringLiteral("# New note\n\n") : text;
    if (!writeFile(uuid, body))
        return QVariantMap();
    QVariantMap meta;
    meta[QStringLiteral("pinned")] = false;
    meta[QStringLiteral("created")] = QDateTime::currentMSecsSinceEpoch();
    m_index.insert(uuid, meta);
    saveIndex();
    reload();
    return getNote(uuid);
}

bool NoteStore::writeFile(const QString &uuid, const QString &text)
{
    QString tmp = noteFilePath(uuid) + QStringLiteral(".tmp");
    QFile f(tmp);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
        return false;
    f.write(text.toUtf8());
    f.close();
    QFile::remove(noteFilePath(uuid));
    bool ok = QFile::rename(tmp, noteFilePath(uuid));
    if (ok)
        m_watcher->addPath(m_dir.absolutePath());
    return ok;
}

bool NoteStore::saveNote(const QString &uuid, const QString &text)
{
    if (!m_cache.contains(uuid) && !QFile::exists(noteFilePath(uuid)))
        return false;
    if (!writeFile(uuid, text))
        return false;
    m_cache.insert(uuid, parseNote(uuid, text, QFileInfo(noteFilePath(uuid))));
    emit notesChanged();
    return true;
}

QVariantMap NoteStore::getNote(const QString &uuid) const
{
    return m_cache.value(uuid);
}

QString NoteStore::noteText(const QString &uuid) const
{
    return m_cache.value(uuid).value(QStringLiteral("text")).toString();
}

QStringList NoteStore::allUuids() const
{
    return m_cache.keys();
}

QVariantMap NoteStore::firstPinnedNote() const
{
    QVariantMap best;
    qint64 bestModified = -1;
    for (auto it = m_cache.constBegin(); it != m_cache.constEnd(); ++it) {
        const QVariantMap &note = it.value();
        if (!note.value(QStringLiteral("pinned")).toBool()
                || note.value(QStringLiteral("trashed")).toBool())
            continue;
        qint64 modified = note.value(QStringLiteral("modified")).toLongLong();
        if (modified > bestModified) {
            bestModified = modified;
            best = note;
        }
    }
    return best;
}

QStringList NoteStore::tagsInText(const QString &text) const
{
    QStringList tags;
    static const QRegularExpression re(QStringLiteral("(?:^|\\s)#([A-Za-z0-9_][A-Za-z0-9_/-]*)"));
    bool inFence = false;
    const QStringList lines = text.split(QLatin1Char('\n'));
    for (const QString &raw : lines) {
        QString line = raw;
        if (line.trimmed().startsWith(QStringLiteral("```"))) {
            inFence = !inFence;
            continue;
        }
        if (inFence)
            continue;
        QRegularExpressionMatchIterator it = re.globalMatch(line);
        while (it.hasNext()) {
            QString tag = it.next().captured(1);
            if (!tags.contains(tag))
                tags.append(tag);
        }
    }
    tags.sort(Qt::CaseInsensitive);
    return tags;
}

QStringList NoteStore::tags() const
{
    QSet<QString> all;
    for (const QVariantMap &note : m_cache) {
        if (note.value(QStringLiteral("trashed")).toBool())
            continue;
        const QStringList noteTags = note.value(QStringLiteral("tags")).toStringList();
        for (const QString &t : noteTags)
            all.insert(t);
    }
    QStringList result = all.toList();
    result.sort(Qt::CaseInsensitive);
    return result;
}

bool NoteStore::deleteNote(const QString &uuid)
{
    QString text = noteText(uuid);
    if (text.isEmpty() && !m_cache.contains(uuid))
        return false;
    if (!tagsInText(text).contains(QLatin1String(TRASH_TAG))) {
        if (!text.endsWith(QLatin1Char('\n')))
            text += QLatin1Char('\n');
        text += QStringLiteral("#") + QLatin1String(TRASH_TAG) + QLatin1Char('\n');
        return saveNote(uuid, text);
    }
    return true;
}

bool NoteStore::restoreNote(const QString &uuid)
{
    QString text = noteText(uuid);
    static const QRegularExpression re(QStringLiteral("(?:^|\\s)#trash(?![A-Za-z0-9_/-])"));
    text.replace(re, QStringLiteral(" "));
    text.replace(QRegularExpression(QStringLiteral("\\n{3,}")), QStringLiteral("\n\n"));
    return saveNote(uuid, text);
}

bool NoteStore::purgeNote(const QString &uuid)
{
    QFile f(noteFilePath(uuid));
    bool ok = f.exists() ? f.remove() : m_cache.contains(uuid);
    m_index.remove(uuid);
    saveIndex();
    m_cache.remove(uuid);
    emit notesChanged();
    return ok;
}

bool NoteStore::setPinned(const QString &uuid, bool pinned)
{
    if (!m_cache.contains(uuid))
        return false;
    QVariantMap meta = m_index.value(uuid).toMap();
    meta[QStringLiteral("pinned")] = pinned;
    m_index.insert(uuid, meta);
    saveIndex();
    QVariantMap note = m_cache.value(uuid);
    note[QStringLiteral("pinned")] = pinned;
    m_cache.insert(uuid, note);
    emit notesChanged();
    return true;
}

bool NoteStore::isPinned(const QString &uuid) const
{
    return m_cache.value(uuid).value(QStringLiteral("pinned"), false).toBool();
}

bool NoteStore::toggleCheckbox(const QString &uuid, int checkboxIndex)
{
    QString text = noteText(uuid);
    if (text.isEmpty())
        return false;
    static const QRegularExpression re(QStringLiteral("^\\s*[-*+]\\s+\\[([ xX])\\]"));
    int seen = 0;
    QString out;
    bool changed = false;
    QTextStream in(&text);
    while (!in.atEnd()) {
        QString line = in.readLine();
        QRegularExpressionMatch m = re.match(line);
        if (m.hasMatch()) {
            if (seen == checkboxIndex) {
                QChar c = m.captured(1).at(0) == QLatin1Char(' ') ? QLatin1Char('x') : QLatin1Char(' ');
                line.replace(m.capturedStart(1), 1, QString(c));
                changed = true;
            }
            seen++;
        }
        out += line + QLatin1Char('\n');
    }
    if (!changed)
        return false;
    return saveNote(uuid, out);
}

QString NoteStore::exportHtml(const QString &uuid) const
{
    return MarkdownParser::toHtmlStatic(noteText(uuid));
}

QString NoteStore::exportNote(const QString &uuid, const QString &format) const
{
    QString text = noteText(uuid);
    if (text.isEmpty() && !m_cache.contains(uuid))
        return QString();
    QString ext = format == QLatin1String("html") ? QStringLiteral("html")
                : format == QLatin1String("txt")  ? QStringLiteral("txt")
                                                  : QStringLiteral("md");
    QString body = ext == QLatin1String("html") ? MarkdownParser::toHtmlStatic(text) : text;
    QDir outDir(QDir::homePath() + QStringLiteral("/Documents/sealnotes-export"));
    outDir.mkpath(outDir.absolutePath());
    QString title = m_cache.value(uuid).value(QStringLiteral("title")).toString();
    QString safe = title;
    static const QRegularExpression badChars(QStringLiteral("[^A-Za-z0-9_.-]+"));
    safe.replace(badChars, QStringLiteral("_"));
    if (safe.isEmpty())
        safe = uuid;
    QString path = outDir.absoluteFilePath(safe + QLatin1Char('.') + ext);
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
        return QString();
    f.write(body.toUtf8());
    return path;
}
