#include "note_module.h"

#include <QDebug>
#include <QUuid>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QStandardPaths>
#include <QDir>
#include <QFile>

NoteModule::NoteModule(QObject *parent)
    : QObject(parent)
{
    loadNotes();
    qDebug() << "NoteModule: initialized with" << m_notes.size() << "notes";
}

QString NoteModule::createNote(const QString &title, const QString &body) {
    QString id = generateId();
    Note note;
    note.id = id;
    note.title = title;
    note.body = body;
    m_notes[id] = note;
    saveNotes();
    emit notesChanged();
    qDebug() << "NoteModule: note created" << id;
    return id;
}

QVariantList NoteModule::getNotes() const {
    QVariantList result;
    for (const auto &note : m_notes) {
        QVariantMap map;
        map["id"] = note.id;
        map["title"] = note.title;
        map["body"] = note.body;
        result.append(map);
    }
    return result;
}

void NoteModule::updateNote(const QString &id, const QString &body) {
    if (!m_notes.contains(id)) return;
    m_notes[id].body = body;
    saveNotes();
    emit notesChanged();
    qDebug() << "NoteModule: note updated" << id;
}

void NoteModule::deleteNote(const QString &id) {
    if (!m_notes.contains(id)) return;
    m_notes.remove(id);
    saveNotes();
    emit notesChanged();
    qDebug() << "NoteModule: note deleted" << id;
}

void NoteModule::initLogos(LogosAPI *logosAPIInstance) {
    Q_UNUSED(logosAPIInstance)
    qDebug() << "NoteModule: initLogos called";
}

QString NoteModule::generateId() {
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}

void NoteModule::loadNotes() {
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/notes.json";
    QFile file(dataPath);
    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "NoteModule: no existing notes file";
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();

    if (!doc.isArray()) return;

    for (const auto &noteVal : doc.array()) {
        if (!noteVal.isObject()) continue;
        auto obj = noteVal.toObject();
        Note note;
        note.id = obj["id"].toString();
        note.title = obj["title"].toString();
        note.body = obj["body"].toString();
        if (!note.id.isEmpty()) {
            m_notes[note.id] = note;
        }
    }
    qDebug() << "NoteModule: loaded" << m_notes.size() << "notes";
}

void NoteModule::saveNotes() {
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dataPath);

    QJsonArray array;
    for (const auto &note : m_notes) {
        QJsonObject obj;
        obj["id"] = note.id;
        obj["title"] = note.title;
        obj["body"] = note.body;
        array.append(obj);
    }

    QJsonDocument doc(array);
    QString filePath = dataPath + "/notes.json";
    QFile file(filePath);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        file.close();
        qDebug() << "NoteModule: saved" << m_notes.size() << "notes to" << filePath;
    }
}
