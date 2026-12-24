#include "body.h"
#include "ui_body.h"
#include "dialog.h"
#include "history.h"
#include "mainwindow.h"
#include "storage.h"
#include "workout.h"

#include <QCategoryAxis>
#include <QChart>
#include <QChartView>
#include <QLineSeries>
#include <QPen>
#include <QValueAxis>

Body::Body(QString login, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Body)
    , login(login)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);

    ui->user_welcome->setText("Witaj, " + login);
    showTime();

    //dodanie pierwszego elementu od razu rysuje wykresy
    ui->comboBox->addItems(loadExercises());
}

Body::~Body()
{
    delete ui;
}

void Body::showTime()
{
    User user = loadUser(login);
    ui->timer_label->setText("Czas na siłowni:\n\n" + QString::number(user.hours) + " h " + QString::number(user.minutes) + " min");
}

void Body::showCharts(QString exercise)
{
    //w pliku na każdą serię przypadają 3 linie: data, powtórzenia, ciężar
    QStringList data = readLines(exerciseFile(login, exercise));

    QStringList dates;
    QList<double> reps;
    QList<double> weights;
    for(int i = 0; i+2 < data.size(); i+=3){
        dates.append(data[i]);
        reps.append(data[i+1].toDouble());
        weights.append(data[i+2].toDouble());
    }

    drawChart(ui->weight_chart, dates, weights, QColor(0x0b, 0xb3, 0xa7));
    drawChart(ui->reps_chart, dates, reps, QColor(0x8a, 0x65, 0xf0));
}

void Body::drawChart(QVBoxLayout *layout, QStringList dates, QList<double> values, QColor color)
{
    //usunięcie poprzedniego wykresu
    QLayoutItem *old = layout->takeAt(0);
    if(old != nullptr){
        delete old->widget();
        delete old;
    }

    QChart *chart = new QChart();
    chart->legend()->hide();

    if(values.isEmpty()){
        chart->setTitle("Brak danych dla tego ćwiczenia");
    }else{
        QLineSeries *series = new QLineSeries();
        double max = 0;
        for(int i = 0; i < values.size(); i++){
            series->append(i, values[i]);
            if(values[i] > max)
                max = values[i];
        }

        QPen pen(color);
        pen.setWidth(4);
        series->setPen(pen);
        series->setPointsVisible(true); //przy jednym wpisie nie ma linii, sam punkt

        chart->addSeries(series);

        //data tylko przy pierwszej serii z danego dnia
        QList<int> newDays;
        for(int i = 0; i < dates.size(); i++){
            if(i == 0 || dates[i] != dates[i-1])
                newDays.append(i);
        }

        //przy wielu treningach podpisujemy co któryś, żeby daty na siebie nie wchodziły
        QCategoryAxis *axisX = new QCategoryAxis();
        axisX->setLabelsPosition(QCategoryAxis::AxisLabelsPositionOnValue);
        int step = newDays.size()/8 + 1;
        for(int i = 0; i < newDays.size(); i+=step){
            axisX->append(dates[newDays[i]], newDays[i]);
        }
        axisX->setRange(-0.5, values.size()-0.5);

        QValueAxis *axisY = new QValueAxis();
        axisY->setRange(0, max > 0 ? max*1.1 : 1);
        axisY->applyNiceNumbers(); //okrągłe wartości na osi
        axisY->setLabelFormat("%g");

        chart->addAxis(axisX, Qt::AlignBottom);
        chart->addAxis(axisY, Qt::AlignLeft);
        series->attachAxis(axisX);
        series->attachAxis(axisY);
    }

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    layout->addWidget(chartView);
}

void Body::on_comboBox_currentTextChanged(const QString &exercise)
{
    showCharts(exercise);
}

void Body::on_add_workout_btn_clicked()
{
    Workout workout(login, this);
    if(workout.exec() == QDialog::Accepted){
        showTime();
        showCharts(ui->comboBox->currentText());
    }
}

void Body::on_actionWyloguj_triggered()
{
    MainWindow *mw = new MainWindow();
    mw->show();
    this->close();
}

void Body::on_actionDodaj_niestandardowe_wiczenie_triggered()
{
    Dialog dialog(this);
    if(dialog.exec() == QDialog::Accepted){
        ui->comboBox->addItem(dialog.name());
        ui->comboBox->setCurrentText(dialog.name());
    }
}

void Body::on_actionHistoria_Trening_w_triggered()
{
    history his(login, this);
    his.exec();
}
