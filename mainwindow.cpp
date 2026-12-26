#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "body.h"
#include "hub.h"
#include "storage.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_login_btn_clicked()
{
    QString login = ui->login_inpt->text().trimmed();
    QString password = ui->haslo_inpt->text();

    ui->login_alert->setText("");
    ui->password_alert->setText("");

    if(login == ""){
        ui->login_alert->setText("Podaj login");
    }else if(!userExists(login)){
        ui->login_alert->setText("Taki użytkownik nie istnieje.\nSprawdź poprawność lub załóż konto");
    }else if(!passwordCorrect(login, password)){
        ui->password_alert->setText("Niepoprawne hasło");
    }else{
        Body *body = new Body(login);
        body->show();
        this->close();
    }
}

void MainWindow::on_haslo_inpt_returnPressed()
{
    on_login_btn_clicked();
}

void MainWindow::on_sign_in_clicked()
{
    Hub hub(this);
    if(hub.exec() == QDialog::Accepted){
        //konto założone, od razu wpisujemy login
        ui->login_inpt->setText(hub.login());
        ui->haslo_inpt->setText("");
        ui->haslo_inpt->setFocus();
        ui->login_alert->setText("");
        ui->password_alert->setText("");
    }
}
