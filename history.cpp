#include "history.h"
#include "ui_history.h"
#include "storage.h"

history::history(QString login, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::history)
{
    ui->setupUi(this);

    //w pliku na zmianę: data, nazwa treningu
    QStringList lines = readLines(historyFile(login));

    QString text;
    for(int i = 0; i+1 < lines.size(); i+=2){
        text.append("<p><b>" + lines[i].toHtmlEscaped() + "</b><br>" + lines[i+1].toHtmlEscaped() + "</p>");
    }
    if(text == "")
        text = "Nie masz jeszcze żadnych treningów";

    ui->label->setText(text);
}

history::~history()
{
    delete ui;
}
