#include "SandboxWidget.hpp"
#include <QPainter>

SandboxWidget::SandboxWidget(QWidget *parent) 
    : QWidget(parent), m_sandbox(200, 150) {
    setMinimumSize(800, 600);
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &SandboxWidget::simulationStep);
    m_timer->start(16); 
}

void SandboxWidget::simulationStep() {
    if (!m_isPaused) {
        if (m_isMousePressed) {
            applyBrush(m_lastMousePos);
        }
        m_sandbox.update();
        update();
    }
}

void SandboxWidget::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    QImage img((const uchar*)m_sandbox.getData(), m_sandbox.getWidth(), m_sandbox.getHeight(), QImage::Format_ARGB32);
    painter.drawImage(rect(), img);
}

void SandboxWidget::applyBrush(const QPointF& pos) {
    int gx = pos.x() * m_sandbox.getWidth() / width();
    int gy = pos.y() * m_sandbox.getHeight() / height();
    
    for (int dy = -m_brushSize; dy <= m_brushSize; ++dy) {
        for (int dx = -m_brushSize; dx <= m_brushSize; ++dx) {
            if (dx*dx + dy*dy <= m_brushSize*m_brushSize) {
                m_sandbox.setParticle(gx + dx, gy + dy, m_selectedType);
            }
        }
    }
}

void SandboxWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        m_isMousePressed = true;
        m_lastMousePos = event->position();
        applyBrush(m_lastMousePos);
        update();
    }
}

void SandboxWidget::mouseMoveEvent(QMouseEvent *event) {
    if (event->buttons() & Qt::LeftButton) {
        m_lastMousePos = event->position();
        applyBrush(m_lastMousePos);
        update();
    }
}

void SandboxWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        m_isMousePressed = false;
    }
}
