#include "workout.h"
#include "ui_workout.h"
#include "storage.h"

#include <QDate>
#include <QTime>

Workout::Workout(QString login, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Workout)
    , login(login)
{
    ui->setupUi(this);

    ui->comboBox->addItems(loadExercises());
    ui->exercise_label->setText("Ćwiczenie 1");
    ui->workout_alert->setText("");
    ui->dateEdit->setDate(QDate::currentDate());
}

Workout::~Workout()
{
    delete ui;
}

void Workout::on_add_exercise_btn_clicked()
{
    bool repsOk = false;
    bool weightOk = false;
    int reps = ui->reps_input->text().trimmed().toInt(&repsOk);
    //ciężar można wpisać z przecinkiem albo z kropką
    double weight = ui->weight_input->text().trimmed().replace(",", ".").toDouble(&weightOk);

    if(!repsOk || reps <= 0){
        ui->workout_alert->setText("Podaj liczbę powtórzeń (liczba całkowita większa od 0)");
    }else if(!weightOk || !(weight >= 0 && weight <= 1000)){
        ui->workout_alert->setText("Podaj ciężar w kg (0, jeśli ćwiczysz bez obciążenia)");
    }else{
        ExerciseSet set;
        set.exercise = ui->comboBox->currentText();
        set.reps = reps;
        set.weight = weight;
        sets.append(set);

        ui->reps_input->setText("");
        ui->weight_input->setText("");
        ui->reps_input->setFocus();
        ui->exercise_label->setText("Ćwiczenie " + QString::number(sets.size()+1));
        ui->workout_alert->setText("Dodano: " + set.exercise + ", " + QString::number(reps) + " x " + QString::number(weight) + " kg");
    }
}

bool Workout::saveWorkout()
{
    QString date = ui->dateEdit->date().toString("dd.MM.yyyy");

    for(int i = 0; i < sets.size(); i++){
        QStringList lines = {date, QString::number(sets[i].reps), QString::number(sets[i].weight)};
        if(!appendLines(exerciseFile(login, sets[i].exercise), lines))
            return false;
    }

    if(!appendLines(historyFile(login), {date, ui->workout_title->text().trimmed()}))
        return false;

    //doliczenie czasu treningu
    int trainingMinutes = ui->start_time->time().secsTo(ui->end_time->time())/60;
    User user = loadUser(login);
    int total = user.hours*60 + user.minutes + trainingMinutes;
    user.hours = total/60;
    user.minutes = total%60;
    return saveUser(login, user);
}

void Workout::on_save_button_clicked()
{
    if(ui->workout_title->text().trimmed() == ""){
        ui->workout_alert->setText("Podaj nazwę treningu");
    }else if(ui->end_time->time() <= ui->start_time->time()){
        ui->workout_alert->setText("Godzina końca musi być późniejsza niż godzina startu");
    }else if(ui->reps_input->text() != "" || ui->weight_input->text() != ""){
        ui->workout_alert->setText("Kliknij \"Dodaj ćwiczenie\" albo wyczyść wpisane powtórzenia i ciężar");
    }else if(sets.isEmpty()){
        ui->workout_alert->setText("Dodaj co najmniej jedno ćwiczenie :)");
    }else if(!saveWorkout()){
        ui->workout_alert->setText("Nie udało się zapisać treningu na dysku");
    }else{
        this->accept();
    }
}

void Workout::on_cancel_button_clicked()
{
    this->reject();
}
