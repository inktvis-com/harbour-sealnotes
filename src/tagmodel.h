#ifndef TAGMODEL_H
#define TAGMODEL_H

#include <QAbstractListModel>
#include <QVariantList>

class NoteStore;

/*
 * Flat list of all tags across non-trashed notes, with nesting depth.
 * "#work/projects" appears as depth-1 entry "projects" under depth-0 "work".
 * Roles: Name (full path), Label (last segment), Depth, Count.
 */
class TagModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int count READ rowCount NOTIFY countChanged)

public:
    enum Roles {
        NameRole = Qt::UserRole + 1,
        LabelRole,
        DepthRole,
        CountRole
    };

    explicit TagModel(QObject *parent = nullptr);

    void setStore(NoteStore *store);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

signals:
    void countChanged();

public slots:
    void refresh();

private:
    NoteStore *m_store;
    struct TagEntry {
        QString name;
        QString label;
        int depth;
        int count;
    };
    QList<TagEntry> m_tags;
};

#endif // TAGMODEL_H
