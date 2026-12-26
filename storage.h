#ifndef STORAGE_H
#define STORAGE_H

#include <QString>
#include <QStringList>

// Wszystkie dane są w plikach tekstowych w folderze userData obok programu:
//
// userData/cwiczenia.txt                          - lista ćwiczeń, jedno w linii
// userData/users/<login>/profil.txt               - dane konta (patrz struct User)
// userData/users/<login>/historia.txt             - na zmianę: data i nazwa treningu
// userData/users/<login>/cwiczenia/<nazwa>.txt    - na zmianę: data, powtórzenia, ciężar

struct User
{
    QString salt;
    QString passwordHash;
    int age = 0;
    int hours = 0;      //łączny czas na siłowni
    int minutes = 0;
};

//ścieżki do plików
QString userFolder(QString login);
QString historyFile(QString login);
QString exerciseFile(QString login, QString exercise);

//czytanie i pisanie plików linia po linii
QStringList readLines(QString path);
bool writeLines(QString path, QStringList lines);
bool appendLines(QString path, QStringList lines);

//konta
bool userExists(QString login);
bool createUser(QString login, QString password, int age);
bool passwordCorrect(QString login, QString password);
User loadUser(QString login);
bool saveUser(QString login, User user);

//ćwiczenia
QStringList loadExercises();
bool addExercise(QString name);

#endif // STORAGE_H
