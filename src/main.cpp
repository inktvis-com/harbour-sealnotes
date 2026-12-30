#include <QGuiApplication>
#include <QQuickView>
#include <QQmlContext>
#include <sailfishapp.h>

#include "notestore.h"
#include "notemodel.h"
#include "tagmodel.h"
#include "markdownparser.h"

int main(int argc, char *argv[])
{
    QScopedPointer<QGuiApplication> app(SailfishApp::application(argc, argv));
    app->setOrganizationName(QStringLiteral("harbour-sealnotes"));
    app->setApplicationName(QStringLiteral("harbour-sealnotes"));
    QScopedPointer<QQuickView> view(SailfishApp::createView());

    NoteStore noteStore;
    NoteModel noteModel;
    noteModel.setStore(&noteStore);
    TagModel tagModel;
    tagModel.setStore(&noteStore);
    MarkdownParser markdownParser;

    view->rootContext()->setContextProperty(QStringLiteral("noteStore"), &noteStore);
    view->rootContext()->setContextProperty(QStringLiteral("noteModel"), &noteModel);
    view->rootContext()->setContextProperty(QStringLiteral("tagModel"), &tagModel);
    view->rootContext()->setContextProperty(QStringLiteral("markdown"), &markdownParser);

    view->setSource(SailfishApp::pathToMainQml());
    view->showFullScreen();

    return app->exec();
}
