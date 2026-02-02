#ifndef OGLWIDGET_H
#define OGLWIDGET_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QMatrix4x4>
#include <QMouseEvent>
#include <QLabel>
#include <QSet>
#include <algorithm>
#include "GCodeStructs.h"

class OGLWidget : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT

public:
    explicit OGLWidget(QWidget *parent = nullptr);

    void setData(const QList<WorkpiecePoint> &data);
    void setTubeSettings(TubeType type, double size);
    void setVectorsVisible(bool visible);

    enum ViewAngle
    {
        ViewFront,
        ViewBack,
        ViewLeft,
        ViewRight,
        ViewTop,
        ViewBottom,
        ViewISO
    };
    void setViewAngle(ViewAngle view);

    void setOverlayWidgets(QWidget *btnContainer, QLabel *label);
    float getCurrentZoom() const { return m_zoom; }

signals:
    void zoomChanged(float zoom);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private:
    QList<WorkpiecePoint> m_data;
    bool m_showVectors = true;
    TubeType m_currentType = TubeType::Round;
    double m_currentSize = 50.0;

    QWidget *m_overlayBtnContainer = nullptr;
    QLabel *m_overlayLabel = nullptr;

    QMatrix4x4 m_projection;
    QMatrix4x4 m_view;

    QPoint m_lastMousePos;
    float m_rotationX = 0;
    float m_rotationY = 0;
    float m_zoom = -200.0f;

    void drawGrid();
    void drawReferenceGeometry();
    void drawRoundRef();
    void drawSquareRef();
};

#endif // OGLWIDGET_H