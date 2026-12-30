#include "markdownparser.h"

#include <QRegularExpression>
#include <QStringList>

QString MarkdownParser::escapeHtml(const QString &text)
{
    QString s = text;
    s.replace(QLatin1Char('&'), QStringLiteral("&amp;"));
    s.replace(QLatin1Char('<'), QStringLiteral("&lt;"));
    s.replace(QLatin1Char('>'), QStringLiteral("&gt;"));
    s.replace(QLatin1Char('"'), QStringLiteral("&quot;"));
    return s;
}

QString MarkdownParser::renderInline(const QString &text)
{
    QString s = escapeHtml(text);

    // Inline code first so nothing else touches its content.
    static const QRegularExpression codeRe(QStringLiteral("`([^`]+)`"));
    s.replace(codeRe, QStringLiteral("<code>%1</code>"));

    static const QRegularExpression boldRe(QStringLiteral("\\*\\*([^*]+)\\*\\*"));
    s.replace(boldRe, QStringLiteral("<b>%1</b>"));

    static const QRegularExpression italicRe(QStringLiteral("\\*([^*]+)\\*"));
    s.replace(italicRe, QStringLiteral("<i>%1</i>"));

    static const QRegularExpression italicUsRe(QStringLiteral("_([^_]+)_"));
    s.replace(italicUsRe, QStringLiteral("<i>%1</i>"));

    static const QRegularExpression strikeRe(QStringLiteral("~~([^~]+)~~"));
    s.replace(strikeRe, QStringLiteral("<s>%1</s>"));

    static const QRegularExpression linkRe(QStringLiteral("\\[([^\\]]+)\\]\\(([^)]+)\\)"));
    s.replace(linkRe, QStringLiteral("<a href=\"%2\">%1</a>"));

    // Bear-style tags become highlighted spans.
    static const QRegularExpression tagRe(QStringLiteral("(?:^|\\s)#([A-Za-z0-9_][A-Za-z0-9_/-]*)"));
    s.replace(tagRe, QStringLiteral(" <span style=\"color:#e8a33d;font-weight:bold;\">#%1</span>"));

    return s;
}

QString MarkdownParser::toHtmlStatic(const QString &markdown)
{
    QStringList out;
    out << QStringLiteral("<!DOCTYPE html><html><body style=\"font-family:sans-serif;\">");

    bool inFence = false;
    QString fenceLang;
    QString codeBuf;
    bool inList = false;
    bool inQuote = false;
    QString paraBuf;
    int checkboxIndex = 0;

    auto flushPara = [&]() {
        if (!paraBuf.trimmed().isEmpty())
            out << QStringLiteral("<p>") + renderInline(paraBuf.trimmed()) + QStringLiteral("</p>");
        paraBuf.clear();
    };
    auto closeList = [&]() {
        if (inList) {
            out << QStringLiteral("</ul>");
            inList = false;
        }
    };
    auto closeQuote = [&]() {
        if (inQuote) {
            out << QStringLiteral("</blockquote>");
            inQuote = false;
        }
    };

    const QStringList lines = markdown.split(QLatin1Char('\n'));
    for (const QString &raw : lines) {
        QString line = raw;
        QString trimmed = line.trimmed();

        if (trimmed.startsWith(QStringLiteral("```"))) {
            if (inFence) {
                out << QStringLiteral("<pre><code>") + escapeHtml(codeBuf) + QStringLiteral("</code></pre>");
                codeBuf.clear();
                inFence = false;
            } else {
                flushPara(); closeList(); closeQuote();
                inFence = true;
                fenceLang = trimmed.mid(3).trimmed();
                Q_UNUSED(fenceLang);
            }
            continue;
        }
        if (inFence) {
            codeBuf += line + QLatin1Char('\n');
            continue;
        }

        if (trimmed.isEmpty()) {
            flushPara(); closeList(); closeQuote();
            continue;
        }

        static const QRegularExpression headingRe(QStringLiteral("^(#{1,6})\\s+(.*)$"));
        QRegularExpressionMatch hm = headingRe.match(trimmed);
        if (hm.hasMatch()) {
            flushPara(); closeList(); closeQuote();
            int level = hm.captured(1).size();
            out << QStringLiteral("<h%1>%2</h%1>").arg(level).arg(renderInline(hm.captured(2)));
            continue;
        }

        if (trimmed.startsWith(QStringLiteral(">"))) {
            flushPara(); closeList();
            if (!inQuote) {
                out << QStringLiteral("<blockquote>");
                inQuote = true;
            }
            out << QStringLiteral("<p>") + renderInline(trimmed.mid(1).trimmed()) + QStringLiteral("</p>");
            continue;
        }

        static const QRegularExpression checkboxRe(QStringLiteral("^\\s*[-*+]\\s+\\[([ xX])\\]\\s*(.*)$"));
        QRegularExpressionMatch cm = checkboxRe.match(line);
        if (cm.hasMatch()) {
            flushPara(); closeQuote();
            if (!inList)
                out << QStringLiteral("<ul>");
            inList = true;
            bool done = cm.captured(1).at(0) != QLatin1Char(' ');
            QString glyph = done ? QStringLiteral("☑") : QStringLiteral("☐");
            int idx = checkboxIndex++;
            out << QStringLiteral("<li><a href=\"sealnotes://checkbox/%1\" style=\"text-decoration:none;color:inherit;\">%2</a> %3</li>")
                       .arg(idx).arg(glyph).arg(renderInline(cm.captured(2)));
            continue;
        }

        static const QRegularExpression listRe(QStringLiteral("^\\s*[-*+]\\s+(.*)$"));
        QRegularExpressionMatch lm = listRe.match(line);
        if (lm.hasMatch()) {
            flushPara(); closeQuote();
            if (!inList)
                out << QStringLiteral("<ul>");
            inList = true;
            out << QStringLiteral("<li>%1</li>").arg(renderInline(lm.captured(1)));
            continue;
        }

        if (trimmed == QStringLiteral("---") || trimmed == QStringLiteral("***")) {
            flushPara(); closeList(); closeQuote();
            out << QStringLiteral("<hr/>");
            continue;
        }

        closeList(); closeQuote();
        if (paraBuf.isEmpty())
            paraBuf = trimmed;
        else
            paraBuf += QLatin1Char(' ') + trimmed;
    }

    if (inFence)
        out << QStringLiteral("<pre><code>") + escapeHtml(codeBuf) + QStringLiteral("</code></pre>");
    flushPara(); closeList(); closeQuote();

    out << QStringLiteral("</body></html>");
    return out.join(QLatin1Char('\n'));
}
