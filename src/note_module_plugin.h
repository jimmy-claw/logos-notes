#pragma once

#include <QObject>
#include <QString>
#include <QVariantList>

#include "note_module.h"

#include <interface.h>
#include <logos_api.h>

/**
 * NoteModulePlugin — Headless logoscore plugin wrapper.
 *
 * Loaded by logos_host as a shared library. Wraps NoteModule and exposes its
 * methods via QtRO (Qt Remote Objects) for other modules and the QML UI to call.
 *
 * Must NOT use Qt Quick, QML engine, or any GUI classes — only Qt Core/Qml/RemoteObjects.
 */
class NoteModulePlugin : public QObject, public PluginInterface {
    Q_OBJECT
#ifndef NOTE_MODULE_UI_BUILD
    Q_PLUGIN_METADATA(IID PluginInterface_iid FILE "metadata.json")
#endif
    Q_INTERFACES(PluginInterface)

public:
    explicit NoteModulePlugin(QObject *parent = nullptr);

    // ── PluginInterface ─────────────────────────────────────────────────────
    [[nodiscard]] QString name() const override { return QStringLiteral("note_module"); }
    Q_INVOKABLE QString version() const override { return QStringLiteral("0.1.0"); }
    Q_INVOKABLE void initLogos(LogosAPI *api);

    Q_INVOKABLE QString createNote(const QString &title, const QString &body);
    Q_INVOKABLE QVariantList getNotes() const;
    Q_INVOKABLE void updateNote(const QString &id, const QString &body);
    Q_INVOKABLE void deleteNote(const QString &id);

signals:
    void eventResponse(const QString &eventName, const QVariantList &args);

private:
    NoteModule *m_module = nullptr;
    LogosAPI *m_logosAPI = nullptr;
};
