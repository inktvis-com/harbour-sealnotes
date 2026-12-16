#ifndef MARKDOWNPARSER_H
#define MARKDOWNPARSER_H

#include <QObject>
#include <QString>

/*
 * Minimal, dependency-free Markdown -> HTML renderer.
 *
 * Supports the Bear-style subset used by Seal Notes:
 *   #..###### headings, ``` fenced code, > blockquotes,
 *   - / * lists, - [ ] / - [x] checkboxes (rendered as tappable links),
 *   **bold**, *italic*, `code`, ~~strike~~, [text](url), #tags.
 *
 * Pure functions, so it is unit-testable without a UI.
 * Deliberately no Mermaid/math: the API is open for a richer renderer later.
 */
class MarkdownParser : public QObject
{
    Q_OBJECT
public:
    explicit MarkdownParser(QObject *parent = nullptr) : QObject(parent) {}

    Q_INVOKABLE QString toHtml(const QString &markdown) const { return toHtmlStatic(markdown); }

    static QString toHtmlStatic(const QString &markdown);
    static QString escapeHtml(const QString &text);
    static QString renderInline(const QString &text);
};

#endif // MARKDOWNPARSER_H
