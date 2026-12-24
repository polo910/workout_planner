#include <QtTest>
#include <QApplication>
#include <QComboBox>
#include <QDateEdit>
#include <QDir>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QTimeEdit>
#include <QTimer>

#include "body.h"
#include "mainwindow.h"
#include "storage.h"

// Testy klikają po oknach tak jak użytkownik.
// Wykonują się po kolei: konto -> logowanie -> trening -> ćwiczenie -> wylogowanie.
class TestApp : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void zakladanieKonta();
    void logowanie();
    void anulowanyTreningNicNieZapisuje();
    void zapisTreningu();
    void wlasneCwiczenie();
    void wylogowanie();

private:
    void wpisz(QWidget *okno, QString pole, QString tekst);
    void kliknij(QWidget *okno, QString przycisk);
    QString tekst(QWidget *okno, QString label);

    MainWindow *oknoLogowania = nullptr;
    Body *oknoGlowne = nullptr;
};

void TestApp::wpisz(QWidget *okno, QString pole, QString tekst){
    QLineEdit *edit = okno->findChild<QLineEdit*>(pole);
    QVERIFY(edit != nullptr);
    edit->setText(tekst);
}

void TestApp::kliknij(QWidget *okno, QString przycisk){
    QPushButton *button = okno->findChild<QPushButton*>(przycisk);
    QVERIFY(button != nullptr);
    button->click();
}

QString TestApp::tekst(QWidget *okno, QString label){
    QLabel *l = okno->findChild<QLabel*>(label);
    return l != nullptr ? l->text() : "";
}

//szuka otwartego okna danego typu
template<class T>
T* otwarteOkno(){
    for(QWidget *w : QApplication::topLevelWidgets()){
        T *okno = qobject_cast<T*>(w);
        if(okno != nullptr && okno->isVisible())
            return okno;
    }
    return nullptr;
}

void TestApp::initTestCase(){
    //czysty start, bez danych z poprzedniego uruchomienia
    QDir(QCoreApplication::applicationDirPath() + "/userData").removeRecursively();
    oknoLogowania = new MainWindow();
    oknoLogowania->show();
}

void TestApp::zakladanieKonta(){
    //okno konta blokuje program do zamknięcia, więc klikanie w nim odpalamy z timera
    QTimer::singleShot(200, this, [this]{
        QWidget *okno = QApplication::activeModalWidget();
        QVERIFY(okno != nullptr);

        kliknij(okno, "create_acc_btn");
        QVERIFY(tekst(okno, "alert").contains("wszystkie pola"));

        okno->findChild<QSpinBox*>("age_acc")->setValue(22);
        wpisz(okno, "login_acc", "../jan");
        wpisz(okno, "haslo_acc", "tajne1");
        kliknij(okno, "create_acc_btn");
        QVERIFY(tekst(okno, "alert").contains("tylko litery"));

        wpisz(okno, "login_acc", "Jan");
        wpisz(okno, "haslo_acc", "abc");
        kliknij(okno, "create_acc_btn");
        QVERIFY(tekst(okno, "alert").contains("6 znaków"));

        wpisz(okno, "haslo_acc", "zażółć1");
        kliknij(okno, "create_acc_btn");
    });
    kliknij(oknoLogowania, "sign_in");
    QVERIFY(userExists("Jan"));
}

void TestApp::logowanie(){
    wpisz(oknoLogowania, "login_inpt", "nieznany");
    kliknij(oknoLogowania, "login_btn");
    QVERIFY(tekst(oknoLogowania, "login_alert").contains("nie istnieje"));

    wpisz(oknoLogowania, "login_inpt", "Jan");
    wpisz(oknoLogowania, "haslo_inpt", "zle123");
    kliknij(oknoLogowania, "login_btn");
    QCOMPARE(tekst(oknoLogowania, "password_alert"), QString("Niepoprawne hasło"));

    wpisz(oknoLogowania, "haslo_inpt", "zażółć1");
    kliknij(oknoLogowania, "login_btn");
    oknoGlowne = otwarteOkno<Body>();
    QVERIFY(oknoGlowne != nullptr);
}

void TestApp::anulowanyTreningNicNieZapisuje(){
    QVERIFY(oknoGlowne != nullptr);
    QTimer::singleShot(200, this, [this]{
        QWidget *okno = QApplication::activeModalWidget();
        QVERIFY(okno != nullptr);
        wpisz(okno, "reps_input", "5");
        wpisz(okno, "weight_input", "50");
        kliknij(okno, "add_exercise_btn");
        kliknij(okno, "cancel_button");
    });
    kliknij(oknoGlowne, "add_workout_btn");
    QVERIFY(readLines(exerciseFile("Jan", loadExercises()[0])).isEmpty());
}

void TestApp::zapisTreningu(){
    QVERIFY(oknoGlowne != nullptr);
    QTimer::singleShot(200, this, [this]{
        QWidget *okno = QApplication::activeModalWidget();
        QVERIFY(okno != nullptr);
        wpisz(okno, "workout_title", "Nogi");
        okno->findChild<QDateEdit*>("dateEdit")->setDate(QDate(2026, 12, 1));
        okno->findChild<QTimeEdit*>("start_time")->setTime(QTime(17, 30));
        okno->findChild<QTimeEdit*>("end_time")->setTime(QTime(18, 45));

        wpisz(okno, "reps_input", "abc");
        wpisz(okno, "weight_input", "62,5");
        kliknij(okno, "add_exercise_btn");
        QVERIFY(tekst(okno, "workout_alert").contains("powtórzeń"));

        wpisz(okno, "reps_input", "8");
        kliknij(okno, "add_exercise_btn");
        kliknij(okno, "save_button");
    });
    kliknij(oknoGlowne, "add_workout_btn");

    QStringList seria = {"01.12.2026", "8", "62.5"};
    QStringList trening = {"01.12.2026", "Nogi"};
    QCOMPARE(readLines(exerciseFile("Jan", loadExercises()[0])), seria);
    QCOMPARE(readLines(historyFile("Jan")), trening);
    QVERIFY(tekst(oknoGlowne, "timer_label").contains("1 h 15 min"));
}

void TestApp::wlasneCwiczenie(){
    QVERIFY(oknoGlowne != nullptr);
    QTimer::singleShot(200, this, [this]{
        QWidget *okno = QApplication::activeModalWidget();
        QVERIFY(okno != nullptr);
        wpisz(okno, "exercise_inpt", "a/b");
        kliknij(okno, "add_btn");
        QVERIFY(tekst(okno, "alert").contains("nie może zawierać"));
        wpisz(okno, "exercise_inpt", "Brzuszki");
        kliknij(okno, "add_btn");
    });
    oknoGlowne->findChild<QAction*>("actionDodaj_niestandardowe_wiczenie")->trigger();
    QVERIFY(loadExercises().contains("Brzuszki"));
    QCOMPARE(oknoGlowne->findChild<QComboBox*>("comboBox")->currentText(), QString("Brzuszki"));
}

void TestApp::wylogowanie(){
    QVERIFY(oknoGlowne != nullptr);
    oknoGlowne->findChild<QAction*>("actionWyloguj")->trigger();
    QVERIFY(otwarteOkno<Body>() == nullptr);
    QVERIFY(otwarteOkno<MainWindow>() != nullptr);
}

QTEST_MAIN(TestApp)
#include "test_app.moc"
