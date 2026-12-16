#include "notemodel.h"
#include "notestore.h"

#include <QDateTime>
#include <algorithm>

NoteModel::NoteModel(QObject *parent)
    : QAbstractListModel(parent),
      m_store(nullptr),
      m_showTrash(false)
{
}

void NoteModel::setStore(NoteStore *store)
{
    if (m_store == store)
        return;
    if (m_store)
        disconnect(m_store, &NoteStore::notesChanged, this, &NoteModel::refresh);
    m_store = store;
    if (m_store) {
        connect(m_store, &NoteStore::notesChanged, this, &NoteModel::refresh);
        refresh();
    }
}

void NoteModel::setFilterTag(const QString &tag)
{
    if (m_filterTag == tag)
        return;
    m_filterTag = tag;
    emit filterTagChanged();
    refresh();
}

void NoteModel::setSearchText(const QString &text)
{
    if (m_searchText == text)
        return;
    m_searchText = text;
    emit searchTextChanged();
    refresh();
}

void NoteModel::setShowTrash(bool show)
{
    if (m_showTrash == show)
        return;
    m_showTrash = show;
    emit showTrashChanged();
    refresh();
}

void NoteModel::refresh()
{
    beginResetModel();
    m_notes.clear();
    if (m_store) {
        const QStringList uuids = m_store->allUuids();
        for (const QString &uuid : uuids) {
            QVariantMap note = m_store->getNote(uuid);
            if (matches(note))
                m_notes.append(note);
        }
        std::sort(m_notes.begin(), m_notes.end(), [](const QVariant &a, const QVariant &b) {
            QVariantMap na = a.toMap(), nb = b.toMap();
            bool pa = na.value(QStringLiteral("pinned")).toBool();
            bool pb = nb.value(QStringLiteral("pinned")).toBool();
            if (pa != pb)
                return pa;
            return na.value(QStringLiteral("modified")).toLongLong()
                 > nb.value(QStringLiteral("modified")).toLongLong();
        });
    }
    endResetModel();
    emit countChanged();
}

bool NoteModel::matches(const QVariantMap &note) const
{
    bool trashed = note.value(QStringLiteral("trashed")).toBool();
    if (trashed != m_showTrash)
        return false;
    if (!m_filterTag.isEmpty()) {
        const QStringList tags = note.value(QStringLiteral("tags")).toStringList();
        bool found = false;
        for (const QString &t : tags) {
            if (t.compare(m_filterTag, Qt::CaseInsensitive) == 0
                    || t.startsWith(m_filterTag + QLatin1Char('/'), Qt::CaseInsensitive)) {
                found = true;
                break;
            }
        }
        if (!found)
            return false;
    }
    if (!m_searchText.isEmpty()) {
        QString hay = note.value(QStringLiteral("title")).toString() + QLatin1Char('\n')
                    + note.value(QStringLiteral("text")).toString();
        if (!hay.contains(m_searchText, Qt::CaseInsensitive))
            return false;
    }
    return true;
}

int NoteModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_notes.size();
}

QVariant NoteModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_notes.size())
        return QVariant();
    const QVariantMap note = m_notes.at(index.row()).toMap();
    switch (role) {
    case UuidRole: return note.value(QStringLiteral("uuid"));
    case TitleRole: return note.value(QStringLiteral("title"));
    case PreviewRole: return note.value(QStringLiteral("preview"));
    case ModifiedRole: return note.value(QStringLiteral("modified"));
    case TagsRole: return note.value(QStringLiteral("tags"));
    case PinnedRole: return note.value(QStringLiteral("pinned"));
    case TrashedRole: return note.value(QStringLiteral("trashed"));
    default: return QVariant();
    }
}

QHash<int, QByteArray> NoteModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[UuidRole] = "uuid";
    roles[TitleRole] = "title";
    roles[PreviewRole] = "preview";
    roles[ModifiedRole] = "modified";
    roles[TagsRole] = "tags";
    roles[PinnedRole] = "pinned";
    roles[TrashedRole] = "trashed";
    return roles;
}
