#include "dialog.h"
#include "ui_dialog.h"
#include "storage.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);
}

Dialog::~Dialog()
{
    delete ui;
}

QString Dialog::name()
{
    return ui->exercise_inpt->text().trimmed();
}

//nazwa ćwiczenia jest też nazwą pliku, więc nie może zawierać znaków zabronionych w Windowsie
bool exerciseNameCorrect(QString name){
    QString forbidden = "\\/:*?\"<>|";
    for(int i = 0; i < name.length(); i++){
        if(forbidden.contains(name.at(i)))
            return false;
    }
    return true;
}

void Dialog::on_add_btn_clicked()
{
    if(name() == "")
        ui->alert->setText("Wpisz nazwę ćwiczenia");
    else if(!exerciseNameCorrect(name()))
        ui->alert->setText("Nazwa nie może zawierać znaków \\ / : * ? \" < > |");
    else if(loadExercises().contains(name(), Qt::CaseInsensitive))
        ui->alert->setText("Takie ćwiczenie już jest na liście");
    else if(!addExercise(name()))
        ui->alert->setText("Nie udało się zapisać ćwiczenia na dysku");
    else
        this->accept();
}

void Dialog::on_cancel_btn_clicked()
{
    this->reject();
}
