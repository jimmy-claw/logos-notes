#pragma once

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QMap>

class LogosAPI;  // Forward declaration

/**
 * NoteModule — Notes management for Logos UI plugin.
 *
 * Exposes notes functionality to QML via setContextProperty("noteModule")
 * Uses kv_module for persistent storage.
 */
class NoteModule : public QObject {
    Q_OBJECT

public:
    explicit NoteModule(QObject *parent = nullptr);

    Q_INVOKABLE QString createNote(const QString &title, const QString &body);
    Q_INVOKABLE QVariantList getNotes() const;
    Q_INVOKABLE void updateNote(const QString &id, const QString &body);
    Q_INVOKABLE void deleteNote(const QString &id);

    void initLogos(LogosAPI *logosAPIInstance);

signals:
    void notesChanged();
    void eventResponse(const QString &eventName, const QVariantList &args);

private:
    struct Note {
        QString id;
        QString title;
        QString body;
    };

    QMap<QString, Note> m_notes;
    LogosAPI *m_logosAPI = nullptr;

    QString generateId();
    void loadNotes();
    void saveNotes();
};
