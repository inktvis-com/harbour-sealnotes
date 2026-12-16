#include <QtTest>
#include <QTemporaryDir>

#include "notestore.h"
#include "markdownparser.h"

class TestNoteStore : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void createAndRead();
    void tagsParsed();
    void trashAndRestore();
    void pinning();
    void toggleCheckbox();
    void exportHtml();
    void cleanupTestCase();

private:
    QTemporaryDir *m_dir = nullptr;
    NoteStore *m_store = nullptr;
};

void TestNoteStore::initTestCase()
{
    m_dir = new QTemporaryDir();
    QVERIFY(m_dir->isValid());
    m_store = new NoteStore(m_dir->path(), this);
}

void TestNoteStore::createAndRead()
{
    QVariantMap note = m_store->createNote("# Shopping\n\n- milk\n- eggs\n");
    QVERIFY(!note.isEmpty());
    QString uuid = note.value("uuid").toString();
    QVERIFY(!uuid.isEmpty());
    QVERIFY(QFile::exists(m_store->noteFilePath(uuid)));
    QCOMPARE(m_store->getNote(uuid).value("title").toString(), QStringLiteral("Shopping"));
    QVERIFY(m_store->noteText(uuid).contains(QStringLiteral("milk")));
    QCOMPARE(m_store->allUuids().size(), 1);
}

void TestNoteStore::tagsParsed()
{
    QStringList tags = m_store->tagsInText(
        QStringLiteral("# Title\n\nSome text #work and #home/projects plus #trash\n"));
    QVERIFY(tags.contains(QStringLiteral("work")));
    QVERIFY(tags.contains(QStringLiteral("home/projects")));
    QVERIFY(tags.contains(QStringLiteral("trash")));
    // headings are not tags
    QVERIFY(!tags.contains(QStringLiteral("Title")));
    // tags inside code fences are ignored
    QStringList fenced = m_store->tagsInText(QStringLiteral("```\n#nottag\n```\n#realtag\n"));
    QVERIFY(!fenced.contains(QStringLiteral("nottag")));
    QVERIFY(fenced.contains(QStringLiteral("realtag")));
}

void TestNoteStore::trashAndRestore()
{
    QVariantMap note = m_store->createNote("# Temp\n\nbody\n");
    QString uuid = note.value("uuid").toString();
    QVERIFY(m_store->deleteNote(uuid));
    QVERIFY(m_store->getNote(uuid).value("trashed").toBool());
    QVERIFY(m_store->restoreNote(uuid));
    QVERIFY(!m_store->getNote(uuid).value("trashed").toBool());
    QVERIFY(m_store->purgeNote(uuid));
    QVERIFY(!m_store->allUuids().contains(uuid));
}

void TestNoteStore::pinning()
{
    QVariantMap note = m_store->createNote("# Pinned?\n");
    QString uuid = note.value("uuid").toString();
    QVERIFY(!m_store->isPinned(uuid));
    QVERIFY(m_store->setPinned(uuid, true));
    QVERIFY(m_store->isPinned(uuid));
    QVERIFY(m_store->firstPinnedNote().value("uuid").toString() == uuid);
    QVERIFY(m_store->setPinned(uuid, false));
    QVERIFY(!m_store->isPinned(uuid));
}

void TestNoteStore::toggleCheckbox()
{
    QVariantMap note = m_store->createNote("# Todos\n\n- [ ] task one\n- [x] task two\n");
    QString uuid = note.value("uuid").toString();
    QVERIFY(m_store->toggleCheckbox(uuid, 0));
    QVERIFY(m_store->noteText(uuid).contains(QStringLiteral("- [x] task one")));
    QVERIFY(m_store->toggleCheckbox(uuid, 0));
    QVERIFY(m_store->noteText(uuid).contains(QStringLiteral("- [ ] task one")));
}

void TestNoteStore::exportHtml()
{
    QVariantMap note = m_store->createNote(
        QStringLiteral("# Hi\n\n**bold** and *italic* and `code` and ~~gone~~\n\n- [ ] todo\n"));
    QString uuid = note.value("uuid").toString();
    QString html = m_store->exportHtml(uuid);
    QVERIFY(html.contains(QStringLiteral("<h1>Hi</h1>")));
    QVERIFY(html.contains(QStringLiteral("<b>bold</b>")));
    QVERIFY(html.contains(QStringLiteral("<i>italic</i>")));
    QVERIFY(html.contains(QStringLiteral("<code>code</code>")));
    QVERIFY(html.contains(QStringLiteral("<s>gone</s>")));
    QVERIFY(html.contains(QStringLiteral("sealnotes://checkbox/0")));
    QVERIFY(MarkdownParser::toHtmlStatic(QStringLiteral("<script>")).contains(QStringLiteral("&lt;script&gt;")));
}

void TestNoteStore::cleanupTestCase()
{
    delete m_store;
    delete m_dir;
}

QTEST_APPLESS_MAIN(TestNoteStore)
#include "tst_notestore.moc"
