#include <array>
#include <memory>
#include <QWidget>
#include <QPushButton>
#include <QFormLayout>
#include <QColorDialog>
#include "OpenGLW.h"
#include "Settings.h"
#include <QComboBox>

void Settings::openWindow(OpenGLWidget* ogl) {
    auto color1 = std::make_shared<std::array<float, 3>>(std::array<float, 3>{1.0f, 0.0f, 0.0f});
    auto color2 = std::make_shared<std::array<float, 3>>(std::array<float, 3>{1.0f, 1.0f, 1.0f});
    auto colorBg = std::make_shared<std::array<float, 3>>(std::array<float, 3>{0.1f, 0.1f, 0.15f});
    auto textColor = std::make_shared<QColor>(Qt::white);

    QWidget* win = new QWidget();
    win->setWindowTitle("Настройки");
    win->show();

    QFormLayout* layout = new QFormLayout(win);

    QPushButton* btnColor1 = new QPushButton("Цвет центральных линий");
    layout->addRow(btnColor1);

    QColorDialog* dialog1 = new QColorDialog(win);
    dialog1->hide();

    QObject::connect(btnColor1, &QPushButton::clicked,
        [dialog1]() {
            dialog1->show();
        });

    QObject::connect(dialog1, &QColorDialog::currentColorChanged,
        [color1](const QColor& c) {
            (*color1)[0] = c.redF();
            (*color1)[1] = c.greenF();
            (*color1)[2] = c.blueF();
        });

    QPushButton* btnColor2 = new QPushButton("Цвет вторичных линий");
    layout->addRow(btnColor2);

    QColorDialog* dialog2 = new QColorDialog(win);
    dialog2->hide();

    QObject::connect(btnColor2, &QPushButton::clicked,
        [dialog2]() {
            dialog2->show();
        });

    QObject::connect(dialog2, &QColorDialog::currentColorChanged,
        [color2](const QColor& c) {
            (*color2)[0] = c.redF();
            (*color2)[1] = c.greenF();
            (*color2)[2] = c.blueF();
        });

    QPushButton* btnColor3 = new QPushButton("Цвет заднего фона");
    layout->addRow(btnColor3);

    QColorDialog* dialog3 = new QColorDialog(win);
    dialog3->hide();

    QObject::connect(btnColor3, &QPushButton::clicked,
        [dialog3]() {
            dialog3->show();
        });

    QObject::connect(dialog3, &QColorDialog::currentColorChanged,
        [colorBg](const QColor& c) {
            (*colorBg)[0] = c.redF();
            (*colorBg)[1] = c.greenF();
            (*colorBg)[2] = c.blueF();
        });

    QPushButton* btnColor4 = new QPushButton("Цвет текста");
    layout->addRow(btnColor4);

    QColorDialog* dialog4 = new QColorDialog(win);
    dialog4->hide();

    QObject::connect(btnColor4, &QPushButton::clicked,
        [dialog4]() {
            dialog4->show();
        });

    QObject::connect(dialog4, &QColorDialog::currentColorChanged,
        [textColor](const QColor& c) {
            (*textColor) = c;
        });

    QComboBox* lvl = new QComboBox();
    lvl->addItem("1 Уровень");
    lvl->addItem("2 Уровень");
    lvl->addItem("3 Уровень");
    lvl->setCurrentIndex(ogl->level-1);
    layout->addRow(lvl);

    QPushButton* applyBtn = new QPushButton("Применить");
    layout->addRow(applyBtn);

    QObject::connect(applyBtn, &QPushButton::clicked,
        [ogl, color1, color2, colorBg,textColor,lvl]() {
            ogl->setConfig(color1->data(), color2->data(), colorBg->data(),*textColor,lvl->currentIndex()+1);
        });

}