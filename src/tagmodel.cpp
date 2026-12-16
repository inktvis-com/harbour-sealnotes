#include "tagmodel.h"
#include "notestore.h"

#include <QSet>
#include <QMap>

TagModel::TagModel(QObject *parent)
    : QAbstractListModel(parent),
      m_store(nullptr)
{
}

void TagModel::setStore(NoteStore *store)
{
    if (m_store == store)
        return;
    if (m_store)
        disconnect(m_store, &NoteStore::notesChanged, this, &TagModel::refresh);
    m_store = store;
    if (m_store) {
        connect(m_store, &NoteStore::notesChanged, this, &TagModel::refresh);
        refresh();
    }
}

void TagModel::refresh()
{
    beginResetModel();
    m_tags.clear();
    if (m_store) {
        // count[tag] = number of non-trashed notes carrying exactly that tag
        QMap<QString, int> counts;
        for (const QString &uuid : m_store->allUuids()) {
            QVariantMap note = m_store->getNote(uuid);
            if (note.value(QStringLiteral("trashed")).toBool())
                continue;
            const QStringList noteTags = note.value(QStringLiteral("tags")).toStringList();
            for (const QString &t : noteTags)
                counts[t.toLower()]++;
        }
        // build the visible tree in sorted order, parents before children
        QSet<QString> emitted;
        const QStringList all = counts.keys();
        for (const QString &tag : all) {
            QStringList parts = tag.split(QLatin1Char('/'), QString::SkipEmptyParts);
            QString path;
            for (int depth = 0; depth < parts.size(); ++depth) {
                path = path.isEmpty() ? parts.at(depth) : path + QLatin1Char('/') + parts.at(depth);
                if (emitted.contains(path))
                    continue;
                emitted.insert(path);
                TagEntry e;
                e.name = path;
                e.label = parts.at(depth);
                e.depth = depth;
                e.count = counts.value(path, 0);
                m_tags.append(e);
            }
        }
    }
    endResetModel();
    emit countChanged();
}

int TagModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_tags.size();
}

QVariant TagModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_tags.size())
        return QVariant();
    const TagEntry &e = m_tags.at(index.row());
    switch (role) {
    case NameRole: return e.name;
    case LabelRole: return e.label;
    case DepthRole: return e.depth;
    case CountRole: return e.count;
    default: return QVariant();
    }
}

QHash<int, QByteArray> TagModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[NameRole] = "tagName";
    roles[LabelRole] = "tagLabel";
    roles[DepthRole] = "depth";
    roles[CountRole] = "tagCount";
    return roles;
}
