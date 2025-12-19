#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_drawWidget(nullptr)
{
    ui->setupUi(this);
    setupUI();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupUI()
{
    m_drawWidget = qobject_cast<Draw*>(ui->widget);

    if (m_drawWidget) {
        connect(m_drawWidget, &Draw::statsUpdated, [this](int humans, int zombies) {
            ui->statusbar->showMessage(
                QString("Число: %1 людей, %2 зомби").arg(humans).arg(zombies),
                1000);
        });
    }

    setWindowTitle("Зомби-апокалипсис");
    //resize(700, 500);
}

void MainWindow::on_zombie_clicked()
{
    if (m_drawWidget) {
        int x = rand() % (m_drawWidget->width() - 40) + 20;
        int y = rand() % (m_drawWidget->height() - 40) + 20;
        m_drawWidget->addZombie(x, y);
    }
}

void MainWindow::on_human_clicked()
{
    if (m_drawWidget) {
        int x = rand() % (m_drawWidget->width() - 40) + 20;
        int y = rand() % (m_drawWidget->height() - 40) + 20;
        m_drawWidget->addHuman(x, y);
    }
}


void MainWindow::on_start_clicked()
{
    if (m_drawWidget) m_drawWidget->startSimulation();
}

void MainWindow::on_stop_clicked()
{
    if (m_drawWidget) m_drawWidget->stopSimulation();
}


void MainWindow::on_force_valueChanged(int value)
{

       double strength = value / 100.0;
       ui->force_label->setText(QString::number(strength, 'f', 2));

       if (m_drawWidget) {
           m_drawWidget->setGravityStrength(strength);
       }

}


void MainWindow::on_angle_valueChanged(int value)
{
        ui->angle_label->setText(QString("Угол: %1°").arg(value));

        double angleRadians = value * M_PI / 180.0;
        if (m_drawWidget) {
            m_drawWidget->setCupAngle(angleRadians);
        }
}



void MainWindow::on_comboBox_currentIndexChanged(int index)
{

        Draw::ForceFieldType fieldType;

        switch(index) {
        case 0: fieldType = Draw::ForceFieldType::NONE; break;
        case 1: fieldType = Draw::ForceFieldType::CONSTANT; break;
        case 2: fieldType = Draw::ForceFieldType::GRAVITY_CUP; break;
        case 3: fieldType = Draw::ForceFieldType::VORTEX; break;
        default: fieldType = Draw::ForceFieldType::NONE;
        }

        if (m_drawWidget) {
            m_drawWidget->setForceFieldType(fieldType);
        }

        bool showForGravity = (index == 2);

        ui->force->setVisible(showForGravity);
        ui->angle->setVisible(showForGravity);
        ui->force_label->setVisible(showForGravity);
        ui->angle_label->setVisible(showForGravity);
}


void MainWindow::on_clear_clicked()
{
    if (m_drawWidget) {
          m_drawWidget->clearAll();
    }
}

