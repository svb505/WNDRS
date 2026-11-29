#pragma once
#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include "UI.h"
#include "DataBase.h"

class OpenGLWidget : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT
private:
    int x1 = -10;
    int x2 = 10;
    int y1 = -10;
    int y2 = 10;
    int z1 = -10;
    int z2 = 10;
    int step = 2;
    int count = 5;
    int W = width() / 20;
    int H = -height() / 20;
    float colorCentral[3] = { 1.0f,0.0f,0.0f };
    float colorOthers[3] = { 1.0f,1.0f,1.0f };
    float background[3] = { 0.1f, 0.1f, 0.15f };
    QColor textColor = Qt::white;
    bool start = false;
    float xPoint = 0.0f;
    float yPoint = 0.0f;
    float err = 1.0f;
    int score = 0;
public:
    int level = 1;
    UI* ui;
    explicit OpenGLWidget(QWidget* parent = nullptr,UI* ui = nullptr);
    void drawGrid();
    void setConfig(const float color1[],const float color2[],const float Bg[], QColor _textColor, const int lvl);
    void drawPoint();
    void startGame();
    void keyPressEvent(QKeyEvent* event);
protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    void mousePressEvent(QMouseEvent* event) override;
    QPointF worldToScreen(float x, float y) const;
};
