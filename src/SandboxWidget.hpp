#pragma once
#include <QWidget>
#include <QImage>
#include <QTimer>
#include <QMouseEvent>
#include "Sandbox.hpp"

class SandboxWidget : public QWidget {
    Q_OBJECT
public:
    explicit SandboxWidget(QWidget *parent = nullptr);
    
    void setParticleType(ParticleType type) { m_selectedType = type; }
    void setBrushSize(int size) { m_brushSize = size; }
    void setPaused(bool paused) { m_isPaused = paused; }
    void clearSandbox() { m_sandbox.clear(); update(); }

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private slots:
    void simulationStep();

private:
    void applyBrush(const QPointF& pos);
    
    Sandbox m_sandbox;
    QTimer *m_timer;
    ParticleType m_selectedType = ParticleType::Sand;
    int m_brushSize = 3;
    bool m_isPaused = false;
    bool m_isMousePressed = false;
    QPointF m_lastMousePos;
};
