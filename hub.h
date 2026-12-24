#ifndef HUB_H
#define HUB_H

#include <QDialog>
#include <QString>

namespace Ui {
class Hub;
}

// Okno zakładania konta
class Hub : public QDialog
{
    Q_OBJECT

public:
    explicit Hub(QWidget *parent = nullptr);
    ~Hub();
    QString login();

private slots:
    void on_login_acc_editingFinished();

    void on_create_acc_btn_clicked();

    void on_back_btn_clicked();

private:
    Ui::Hub *ui;
};

#endif // HUB_H
