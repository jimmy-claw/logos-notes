#include "note_ui_component.h"
#include "note_module.h"

#include <QQuickWidget>
#include <QQmlContext>

QWidget* NoteUIComponent::createWidget(LogosAPI* logosAPI) {
    auto* quickWidget = new QQuickWidget();
    quickWidget->setMinimumSize(800, 600);
    quickWidget->setResizeMode(QQuickWidget::SizeRootObjectToView);

    // Create the C++ backend and parent it to the widget (auto-cleanup)
    auto* backend = new NoteModule();
    backend->setParent(quickWidget);

#ifdef LOGOS_CORE_AVAILABLE
    if (logosAPI) {
        backend->initLogos(logosAPI);
    }
#endif

    // Expose the backend to QML as "noteModule"
    // TODO: Change "noteModule" to match your module's name
    quickWidget->rootContext()->setContextProperty("noteModule", backend);

    // Load the main QML file from the embedded resource
    // TODO: Update the resource path prefix to match note_ui.qrc
    quickWidget->setSource(QUrl("qrc:/note_module/MainView.qml"));

    return quickWidget;
}

void NoteUIComponent::destroyWidget(QWidget* widget) {
    delete widget;
}
