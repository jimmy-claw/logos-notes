import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    id: root
    width: 800
    height: 600

    property var currentNote: null

    RowLayout {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 10

        // Left panel: Notes list
        ColumnLayout {
            Layout.preferredWidth: 250
            Layout.fillHeight: true
            spacing: 10

            Text {
                text: "Notes"
                font.pixelSize: 18
                font.bold: true
                color: "#212121"
            }

            Button {
                Layout.fillWidth: true
                text: "New Note"
                onClicked: {
                    const id = noteModule.createNote("New Note", "")
                    currentNote = noteModule.getNotes().find(n => n.id === id)
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: "#fafafa"
                border.color: "#e0e0e0"
                border.width: 1
                radius: 4

                ListView {
                    id: noteList
                    anchors.fill: parent
                    anchors.margins: 5
                    clip: true
                    model: noteModule ? noteModule.getNotes().length : 0

                    delegate: Rectangle {
                        width: noteList.width - 10
                        height: 50
                        color: currentNote && currentNote.id === noteModule.getNotes()[index].id ? "#e3f2fd" : "#ffffff"
                        border.color: "#e0e0e0"
                        border.width: 1
                        radius: 4

                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 8
                            spacing: 8

                            ColumnLayout {
                                Layout.fillWidth: true
                                Layout.fillHeight: true

                                Text {
                                    text: noteModule.getNotes()[index].title
                                    font.pixelSize: 14
                                    font.bold: true
                                    color: "#212121"
                                }

                                Text {
                                    text: noteModule.getNotes()[index].body.substring(0, 30) + "..."
                                    font.pixelSize: 12
                                    color: "#757575"
                                    elide: Text.ElideRight
                                }
                            }
                        }

                        MouseArea {
                            anchors.fill: parent
                            onClicked: currentNote = noteModule.getNotes()[index]
                        }
                    }
                }
            }
        }

        // Right panel: Note editor
        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 10

            TextField {
                id: titleInput
                Layout.fillWidth: true
                placeholderText: "Note title"
                text: currentNote ? currentNote.title : ""
                onEditingFinished: {
                    if (currentNote) {
                        currentNote.title = text
                    }
                }
            }

            TextArea {
                id: bodyInput
                Layout.fillWidth: true
                Layout.fillHeight: true
                placeholderText: "Note content"
                text: currentNote ? currentNote.body : ""
                onTextChanged: {
                    if (currentNote) {
                        noteModule.updateNote(currentNote.id, text)
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 10

                Button {
                    text: "Delete"
                    onClicked: {
                        if (currentNote) {
                            noteModule.deleteNote(currentNote.id)
                            currentNote = null
                        }
                    }
                }

                Item { Layout.fillWidth: true }
            }
        }
    }
}
