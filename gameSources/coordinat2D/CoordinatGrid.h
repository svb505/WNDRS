#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_CoordinatGrid.h"

class CoordinatGrid : public QMainWindow
{
    Q_OBJECT

public:
    CoordinatGrid(QWidget *parent = nullptr);
    ~CoordinatGrid();

private:
    Ui::CoordinatGridClass ui;
};

