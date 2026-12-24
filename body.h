#ifndef BODY_H
#define BODY_H

#include <QColor>
#include <QList>
#include <QMainWindow>
#include <QString>
#include <QStringList>
#include <QVBoxLayout>

namespace Ui {
class Body;
}

// Główne okno po zalogowaniu: wykresy postępów i czas na siłowni
class Body : public QMainWindow
{
    Q_OBJECT

public:
    explicit Body(QString login, QWidget *parent = nullptr);
    ~Body();

private slots:
    void on_add_workout_btn_clicked();

    void on_comboBox_currentTextChanged(const QString &exercise);

    void on_actionWyloguj_triggered();

    void on_actionDodaj_niestandardowe_wiczenie_triggered();

    void on_actionHistoria_Trening_w_triggered();

private:
    void showTime();
    void showCharts(QString exercise);
    void drawChart(QVBoxLayout *layout, QStringList dates, QList<double> values, QColor color);

    Ui::Body *ui;
    QString login;
};

#endif // BODY_H
