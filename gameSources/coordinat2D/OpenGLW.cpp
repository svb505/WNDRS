#include "OpenGLW.h"
#include <GL/gl.h>
#include <QPainter>
#include <QMouseEvent>
#include <QMenu>
#include <QAction>
#include <QMessageBox>
#include <QRandomGenerator>
#include <QString>
#include <QDateTime>
#include "InputDialog.h"
#include "date.h"
#include "Settings.h"

OpenGLWidget::OpenGLWidget(QWidget* parent,UI* ui) : QOpenGLWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);
    setFocus();
    this->ui = ui;
}
void OpenGLWidget::initializeGL()
{
    initializeOpenGLFunctions();

    glClearColor(background[0], background[1], background[2], 1.0f);

    glDisable(GL_DEPTH_TEST);
}
void OpenGLWidget::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glOrtho(x1,x2,y1,y2,z1,z2);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}
void OpenGLWidget::setConfig(const float color1[], const float color2[],const float Bg[], QColor _textColor,const int lvl) {
    for (int i = 0; i < 3; i++) {
        colorCentral[i] = color1[i];
        colorOthers[i] = color2[i];
        background[i] = Bg[i];
    }
    if (lvl == 1) err = 1.0f;
    else if (lvl == 2) err = 0.6f;
    else err = 0.5f;

    textColor = _textColor;
    level = lvl;


    update();
}
void OpenGLWidget::drawGrid() {
    glLineWidth(2.0f);
    glColor3f(colorCentral[0], colorCentral[1], colorCentral[2]);
    glBegin(GL_LINES);

    glVertex2f(x1, 0);
    glVertex2f(x2, 0);

    glVertex2f(0, y1);
    glVertex2f(0, y2);

    glEnd();

    glLineWidth(0.5f);
    glColor3f(colorOthers[0], colorOthers[1], colorOthers[2]);
    glBegin(GL_LINES);

    if (level == 1) {
        for (int x = x1; x < x2; x += step) {
            if (x != 0) {
                glVertex2f(x, y1);
                glVertex2f(x, y2);
            }
        }
        for (int y = y1; y < y2; y += step) {
            if (y != 0) {
                glVertex2f(x1, y);
                glVertex2f(x2, y);
            }
        }
    }
    
    glEnd();

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setFont(QFont("Consolas", 11));
    painter.setPen(textColor);

    if (level == 1 || level == 2) {
        for (int x = x1 + step; x < x2; x += step) {
            QPointF p1 = worldToScreen(x + 0.1, y1 - 0.5);
            QPointF p2 = worldToScreen(x + 0.1, y2 - 0.5);
            painter.drawText(p1, QString::number(x));
            painter.drawText(p2, QString::number(x));

        }
        for (int y = y1; y < y2; y += step) {
            QPointF p1 = worldToScreen(x1 + 0.1, y + 0.2);
            QPointF p2 = worldToScreen(x2 + 0.1, y + 0.2);
            painter.drawText(p1, QString::number(y));
            painter.drawText(p2, QString::number(y));
        }
    }
    else {
        QPointF p1 = worldToScreen(-10.1, -0.5);
        QPointF p2 = worldToScreen(-1.0, -9.9);
        QPointF p3 = worldToScreen(9.5, -0.5);
        QPointF p4 = worldToScreen(-0.7, 9.5);
        painter.drawText(p1, "-10");
        painter.drawText(p2, "-10");
        painter.drawText(p3, "10");
        painter.drawText(p4, "10");

    }
}
QPointF OpenGLWidget::worldToScreen(float x, float y) const
{
    float sx = (x + 10) / 20.0 * width();
    float sy = (10 - y) / 20.0 * height(); 
    return QPointF(sx, sy);
}
void OpenGLWidget::drawPoint() {
    
    glPointSize(12.0f);
    glColor3f(0.0f, 0.5f, 1.0f);
    glBegin(GL_POINTS);
    glVertex2f(xPoint,yPoint);
    glEnd();
}
void OpenGLWidget::paintGL()
{
    glClearColor(background[0], background[1], background[2], 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    drawGrid();

    if (start) {
        drawPoint();
    }

}
void OpenGLWidget::startGame() {
    start = true;
    if (level == 1) {
        xPoint = QRandomGenerator::global()->bounded(-10, 10);
        yPoint = QRandomGenerator::global()->bounded(-10, 10);
    }
    else {
        auto rng = QRandomGenerator::global();
        xPoint = static_cast<float>(rng->generateDouble() * 20.0 - 10.0); 
        yPoint = static_cast<float>(rng->generateDouble() * 20.0 - 10.0);
    }

    InputDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted)
    {
        int x = dlg.firstValue();
        int y = dlg.secondValue();
        QDateTime now = getCurrentDate();
        QString formatted = getConvertedDate(now);

        if (abs(x - xPoint) < err && abs(y - yPoint) < err) {
            QMessageBox::information(this, "XY Координата", "Х и Y Угадан");
            score += level * 2;
            updateData(score, ui->getName(), formatted.toStdString());
        }
        else if (abs(x - xPoint) < err && !abs(y - yPoint) < err) {
            QMessageBox::information(this, "XY Координата", "Х Угадан и Y Не угадан");
            score += level;
            updateData(score, ui->getName(), formatted.toStdString());
        }
        else if (!abs(x - xPoint) < err && abs(y - yPoint) < err) {
            QMessageBox::information(this, "XY Координата", "Х Не угадан и Y Угадан");
            score += level;
            updateData(score, ui->getName(), formatted.toStdString());
        }
        else{
            QMessageBox::information(this, "XY Координата", "Х Не угадан и Y Не угадан");
            score -= level;
            updateData(score, ui->getName(), formatted.toStdString());
        }

        this->parentWidget()->setWindowTitle(QString("Угадай координату    Очки: %1").arg(score));
    }


    update();
}
void OpenGLWidget::keyPressEvent(QKeyEvent* event)
{
    if (!event->isAutoRepeat() && event->key() == Qt::Key_F9)
    {
        startGame();
        event->accept();
        return;
    }

    QOpenGLWidget::keyPressEvent(event);
}
void OpenGLWidget::mousePressEvent(QMouseEvent* event){
    if (event->button() == Qt::RightButton)
    {
        QMenu menu(this);

        QAction* startAction = menu.addAction("Запуск");
        QAction* settingsAction = menu.addAction("Настройки");
        QAction* tournamendAction = menu.addAction("Турнирная таблица");
        QAction* exitAction = menu.addAction("Выход");
        QAction* selectedAction = menu.exec(event->globalPosition().toPoint());
        

        if (selectedAction == startAction)
        {
            startGame();
        }
        else if (selectedAction == settingsAction)
        {
            Settings s;
            s.openWindow(this);
        }
        else if (selectedAction == exitAction)
        {
            QMessageBox::information(this, "Выход", "Закрываем приложение...");
            
            QWidget* topLevel = this->window();
            if (topLevel) topLevel->close();
        }
        else if (selectedAction == tournamendAction) {
            ui->showTournament();
        }
    }
    else
    {
        QOpenGLWidget::mousePressEvent(event);
    };
}