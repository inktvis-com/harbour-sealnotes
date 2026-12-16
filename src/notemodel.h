#ifndef NOTEMODEL_H
#define NOTEMODEL_H

#include <QAbstractListModel>
#include <QVariantList>

class NoteStore;

/*
 * List model backing the note list UI.
 * Roles: Uuid, Title, Preview, Modified (ms), Tags, Pinned, Trashed.
 * Supports filtering by tag, full-text search and a trash-only view.
 * Pinned notes always sort above unpinned, then most-recently-modified first.
 */
class NoteModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(QString filterTag READ filterTag WRITE setFilterTag NOTIFY filterTagChanged)
    Q_PROPERTY(QString searchText READ searchText WRITE setSearchText NOTIFY searchTextChanged)
    Q_PROPERTY(bool showTrash READ showTrash WRITE setShowTrash NOTIFY showTrashChanged)
    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)

public:
    enum Roles {
        UuidRole = Qt::UserRole + 1,
        TitleRole,
        PreviewRole,
        ModifiedRole,
        TagsRole,
        PinnedRole,
        TrashedRole
    };

    explicit NoteModel(QObject *parent = nullptr);

    void setStore(NoteStore *store);

    QString filterTag() const { return m_filterTag; }
    QString searchText() const { return m_searchText; }
    bool showTrash() const { return m_showTrash; }

    void setFilterTag(const QString &tag);
    void setSearchText(const QString &text);
    void setShowTrash(bool show);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

signals:
    void filterTagChanged();
    void searchTextChanged();
    void showTrashChanged();
    void countChanged();

public slots:
    void refresh();

private:
    bool matches(const QVariantMap &note) const;

    NoteStore *m_store;
    QString m_filterTag;
    QString m_searchText;
    bool m_showTrash;
    QVariantList m_notes;
};

#endif // NOTEMODEL_H
