#include "hub.h"
#include "ui_hub.h"
#include "storage.h"

Hub::Hub(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Hub)
{
    ui->setupUi(this);
}

Hub::~Hub()
{
    delete ui;
}

QString Hub::login()
{
    return ui->login_acc->text().trimmed();
}

//login jest też nazwą folderu, więc pozwalamy tylko na litery, cyfry, _ i -
bool loginCorrect(QString login){
    for(int i = 0; i < login.length(); i++){
        QChar c = login.at(i);
        if(!c.isLetterOrNumber() && c != '_' && c != '-')
            return false;
    }
    return login != "";
}

bool passwordStrong(QString password){
    int hasNum = 0;
    for(int i = 0; i < password.length(); i++){
        if(password.at(i).isDigit())
            hasNum++;
    }
    return password.length() >= 6 && hasNum > 0;
}

void Hub::on_login_acc_editingFinished()
{
    if(login() != "" && !loginCorrect(login()))
        ui->alert->setText("Login może zawierać tylko litery, cyfry oraz znaki _ i -");
    else if(loginCorrect(login()) && userExists(login()))
        ui->alert->setText("Użytkownik o takim loginie już istnieje");
    else
        ui->alert->setText("");
}

void Hub::on_create_acc_btn_clicked()
{
    QString password = ui->haslo_acc->text();
    int age = ui->age_acc->value();

    if(login() == "" || password == "" || age == 0)
        ui->alert->setText("Uzupełnij wszystkie pola");
    else if(!loginCorrect(login()))
        ui->alert->setText("Login może zawierać tylko litery, cyfry oraz znaki _ i -");
    else if(userExists(login()))
        ui->alert->setText("Użytkownik o takim loginie już istnieje");
    else if(!passwordStrong(password))
        ui->alert->setText("Hasło musi składać się z co najmniej 6 znaków (w tym co najmniej 1 cyfra)");
    else if(age < 13)
        ui->alert->setText("Musisz mieć co najmniej 13 lat aby korzystać z aplikacji");
    else if(!createUser(login(), password, age))
        ui->alert->setText("Nie udało się zapisać konta na dysku");
    else
        this->accept();
}

void Hub::on_back_btn_clicked()
{
    this->reject();
}
