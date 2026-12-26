#include "storage.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTextStream>
#include <QUuid>

QString dataFolder(){
    return QCoreApplication::applicationDirPath() + "/userData/";
}

QString userFolder(QString login){
    //małe litery, żeby "Jan" i "jan" to było to samo konto na każdym systemie
    return dataFolder() + "users/" + login.toLower() + "/";
}

QString historyFile(QString login){
    return userFolder(login) + "historia.txt";
}

QString exerciseFile(QString login, QString exercise){
    return userFolder(login) + "cwiczenia/" + exercise + ".txt";
}

QString profileFile(QString login){
    return userFolder(login) + "profil.txt";
}

QString exerciseListFile(){
    return dataFolder() + "cwiczenia.txt";
}

QStringList readLines(QString path){
    QStringList lines;
    QFile file(path);
    if(file.open(QIODevice::ReadOnly | QIODevice::Text)){
        QTextStream in(&file);
        while(!in.atEnd()){
            lines.append(in.readLine());
        }
    }
    return lines;
}

bool saveLines(QString path, QStringList lines, QIODevice::OpenMode mode){
    //folder może jeszcze nie istnieć
    QDir().mkpath(QFileInfo(path).path());

    QFile file(path);
    if(!file.open(mode | QIODevice::Text))
        return false;

    QTextStream out(&file);
    for(int i = 0; i < lines.size(); i++){
        out << lines[i] << "\n";
    }
    return true;
}

bool writeLines(QString path, QStringList lines){
    return saveLines(path, lines, QIODevice::WriteOnly);
}

bool appendLines(QString path, QStringList lines){
    return saveLines(path, lines, QIODevice::Append);
}

QString hashPassword(QString password, QString salt){
    QByteArray data = (salt + password).toUtf8();
    return QCryptographicHash::hash(data, QCryptographicHash::Sha256).toHex();
}

bool userExists(QString login){
    return QFile::exists(profileFile(login));
}

User loadUser(QString login){
    User user;
    QStringList lines = readLines(profileFile(login));
    if(lines.size() >= 5){
        user.salt = lines[0];
        user.passwordHash = lines[1];
        user.age = lines[2].toInt();
        user.hours = lines[3].toInt();
        user.minutes = lines[4].toInt();
    }
    return user;
}

bool saveUser(QString login, User user){
    QStringList lines;
    lines.append(user.salt);
    lines.append(user.passwordHash);
    lines.append(QString::number(user.age));
    lines.append(QString::number(user.hours));
    lines.append(QString::number(user.minutes));
    return writeLines(profileFile(login), lines);
}

bool createUser(QString login, QString password, int age){
    User user;
    user.salt = QUuid::createUuid().toString(QUuid::WithoutBraces);
    user.passwordHash = hashPassword(password, user.salt);
    user.age = age;
    return saveUser(login, user);
}

bool passwordCorrect(QString login, QString password){
    User user = loadUser(login);
    if(user.passwordHash == "")
        return false;
    return user.passwordHash == hashPassword(password, user.salt);
}

QStringList loadExercises(){
    QStringList exercises = readLines(exerciseListFile());
    if(exercises.isEmpty()){
        //pierwsze uruchomienie - zapisujemy startową listę
        exercises = {"Przysiad ze sztangą", "Martwy ciąg", "Wyciskanie sztangi leżąc",
                     "Wyciskanie nad głowę", "Wiosłowanie sztangą", "Podciąganie",
                     "Uginanie ramion", "Prostowanie ramion", "Wykroki"};
        writeLines(exerciseListFile(), exercises);
    }
    return exercises;
}

bool addExercise(QString name){
    return appendLines(exerciseListFile(), {name});
}
