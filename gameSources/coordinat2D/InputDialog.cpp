#include "InputDialog.h"
#include <QSpinBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QPushButton>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>

InputDialog::InputDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Введите значения");

    // ===== Используем QDoubleSpinBox вместо QSpinBox =====
    spin1 = new QDoubleSpinBox(this);
    spin2 = new QDoubleSpinBox(this);

    spin1->setRange(-10.0, 10.0);
    spin2->setRange(-10.0, 10.0);

    spin1->setDecimals(1);       
    spin2->setDecimals(1);
    spin1->setSingleStep(0.5); 
    spin2->setSingleStep(0.5);

    // Метки
    QLabel* label1 = new QLabel("X:", this);
    QLabel* label2 = new QLabel("Y:", this);

    // Кнопки
    QPushButton* okBtn = new QPushButton("OK", this);
    QPushButton* cancelBtn = new QPushButton("Отмена", this);

    QObject::connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);
    QObject::connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    // Разметка для спинбоксов и меток
    QGridLayout* grid = new QGridLayout;
    grid->addWidget(label1, 0, 0);
    grid->addWidget(spin1, 0, 1);
    grid->addWidget(label2, 1, 0);
    grid->addWidget(spin2, 1, 1);

    // Разметка для кнопок
    QHBoxLayout* buttons = new QHBoxLayout;
    buttons->addStretch();
    buttons->addWidget(okBtn);
    buttons->addWidget(cancelBtn);

    // Главная вертикальная разметка
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(grid);
    mainLayout->addLayout(buttons);
}

int InputDialog::firstValue() const { return spin1->value(); }
int InputDialog::secondValue() const { return spin2->value(); }
