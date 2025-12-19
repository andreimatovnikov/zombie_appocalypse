#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "draw.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_zombie_clicked();
    void on_human_clicked();
    void on_start_clicked();
    void on_stop_clicked();

    void on_force_valueChanged(int value);

    void on_angle_valueChanged(int value);

    void on_comboBox_currentIndexChanged(int index);

    void on_clear_clicked();

private:
    Ui::MainWindow *ui;
    Draw *m_drawWidget;

    void setupUI();
};

#endif // MAINWINDOW_H
