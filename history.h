#ifndef HISTORY_H
#define HISTORY_H

#include <QDialog>
#include <QString>

namespace Ui {
class history;
}

// Okno z listą zapisanych treningów
class history : public QDialog
{
    Q_OBJECT

public:
    explicit history(QString login, QWidget *parent = nullptr);
    ~history();

private:
    Ui::history *ui;
};

#endif // HISTORY_H
