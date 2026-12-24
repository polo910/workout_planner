#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QString>

namespace Ui {
class Dialog;
}

// Okno dodawania własnego ćwiczenia
class Dialog : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog(QWidget *parent = nullptr);
    ~Dialog();
    QString name();

private slots:
    void on_add_btn_clicked();

    void on_cancel_btn_clicked();

private:
    Ui::Dialog *ui;
};

#endif // DIALOG_H
