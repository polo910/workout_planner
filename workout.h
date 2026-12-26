#ifndef WORKOUT_H
#define WORKOUT_H

#include <QDialog>
#include <QList>
#include <QString>

namespace Ui {
class Workout;
}

struct ExerciseSet
{
    QString exercise;
    int reps;
    double weight;
};

// Okno dodawania treningu
class Workout : public QDialog
{
    Q_OBJECT

public:
    explicit Workout(QString login, QWidget *parent = nullptr);
    ~Workout();

private slots:
    void on_add_exercise_btn_clicked();

    void on_save_button_clicked();

    void on_cancel_button_clicked();

private:
    bool saveWorkout();

    Ui::Workout *ui;
    QString login;
    QList<ExerciseSet> sets; //na dysk trafiają dopiero po kliknięciu "Zapisz"
};

#endif // WORKOUT_H
