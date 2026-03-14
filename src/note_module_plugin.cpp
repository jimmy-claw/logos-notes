#include "note_module_plugin.h"

#include <QDebug>

NoteModulePlugin::NoteModulePlugin(QObject *parent)
    : QObject(parent)
    , m_module(new NoteModule(this))
{
    connect(m_module, &NoteModule::eventResponse,
            this, &NoteModulePlugin::eventResponse);
}

void NoteModulePlugin::initLogos(LogosAPI *api) {
    m_logosAPI = api;
    logosAPI = api;  // PluginInterface base-class field

    if (!m_logosAPI) {
        qWarning() << "NoteModulePlugin: initLogos called with null LogosAPI";
        return;
    }

    m_module->initLogos(api);
    qInfo() << "NoteModulePlugin: initLogos done. version:" << version();
}

QString NoteModulePlugin::createNote(const QString &title, const QString &body) {
    return m_module->createNote(title, body);
}

QVariantList NoteModulePlugin::getNotes() const {
    return m_module->getNotes();
}

void NoteModulePlugin::updateNote(const QString &id, const QString &body) {
    m_module->updateNote(id, body);
}

void NoteModulePlugin::deleteNote(const QString &id) {
    m_module->deleteNote(id);
}
