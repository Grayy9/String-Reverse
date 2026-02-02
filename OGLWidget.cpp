#include "OGLWidget.h"
#include <QtMath>

OGLWidget::OGLWidget(QWidget *parent) : QOpenGLWidget(parent) {}

void OGLWidget::setData(const QList<WorkpiecePoint> &data)
{
    m_data = data;
    update();
}

void OGLWidget::setTubeSettings(TubeType type, double size)
{
    m_currentType = type;
    m_currentSize = size;
    update();
}

void OGLWidget::setVectorsVisible(bool visible)
{
    m_showVectors = visible;
    update();
}

void OGLWidget::setViewAngle(ViewAngle view)
{
    switch (view)
    {
    case ViewFront:
        m_rotationX = 0;
        m_rotationY = 0;
        break;
    case ViewBack:
        m_rotationX = 0;
        m_rotationY = 180;
        break;
    case ViewLeft:
        m_rotationX = 0;
        m_rotationY = 90;
        break;
    case ViewRight:
        m_rotationX = 0;
        m_rotationY = -90;
        break;
    case ViewTop:
        m_rotationX = 90;
        m_rotationY = 0;
        break;
    case ViewBottom:
        m_rotationX = -90;
        m_rotationY = 0;
        break;
    case ViewISO:
        m_rotationX = 30;
        m_rotationY = -45;
        break;
    }
    update();
}

void OGLWidget::setOverlayWidgets(QWidget *btnContainer, QLabel *label)
{
    m_overlayBtnContainer = btnContainer;
    m_overlayLabel = label;
}

void OGLWidget::initializeGL()
{
    initializeOpenGLFunctions();
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
}

void OGLWidget::resizeGL(int w, int h)
{
    m_projection.setToIdentity();
    m_projection.perspective(45.0f, GLfloat(w) / h, 0.1f, 1000.0f);

    if (m_overlayBtnContainer)
    {
        m_overlayBtnContainer->adjustSize();
        m_overlayBtnContainer->move(w - m_overlayBtnContainer->width() - 10, 10);
    }
    if (m_overlayLabel)
    {
        m_overlayLabel->adjustSize();
        m_overlayLabel->move(10, h - m_overlayLabel->height() - 10);
    }
}

void OGLWidget::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    m_view.setToIdentity();
    m_view.translate(0, 0, m_zoom);
    m_view.rotate(m_rotationX, 1, 0, 0);
    m_view.rotate(m_rotationY, 0, 1, 0);
    m_view.translate(-100, 0, 0);

    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(m_projection.constData());
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(m_view.constData());

    drawGrid();
    drawReferenceGeometry();

    if (m_data.isEmpty())
        return;

    if (m_currentType == TubeType::Round)
    {
        // 找出所有切割圆环所在的X坐标
        QSet<float> xPositions;
        for (const auto &p : m_data)
        {
            // 使用一个小的容差来判断X坐标是否相同，防止浮点数误差
            bool found = false;
            for (float existingX : xPositions)
            {
                if (qAbs(existingX - p.position.x()) < 0.1f)
                {
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                xPositions.insert(p.position.x());
            }
        }
        // 将X坐标排序
        QList<float> xList = xPositions.values();
        std::sort(xList.begin(), xList.end());

        // 如果存在多个圆环，则在它们之间绘制连接线
        if (xList.size() > 1)
        {
            glColor3f(1.0f, 1.0f, 0.0f); // 设置为黄色
            glLineWidth(2.0f);           // 线宽与轨迹一致
            glBegin(GL_LINES);

            double radius = m_currentSize / 2.0;
            int segments = 36;
            // 使用与蓝色参考线相同的密度
            for (int i = 0; i < segments; i += 4)
            {
                double theta = 2.0 * M_PI * i / segments;
                float y = radius * cos(theta);
                float z = radius * sin(theta);

                // 连接每一对相邻的圆环位置
                for (int j = 0; j < xList.size() - 1; ++j)
                {
                    float x1 = xList[j];
                    float x2 = xList[j + 1];
                    glVertex3f(x1, y, z);
                    glVertex3f(x2, y, z);
                }
            }
            glEnd();
        }
    }

    // 绘制原始轨迹 (黄色)
    glColor3f(1.0f, 1.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_STRIP);
    for (const auto &p : m_data)
    {
        glVertex3f(p.position.x(), p.position.y(), p.position.z());
    }
    glEnd();

    // 绘制向量 (红色)
    if (m_showVectors)
    {
        glColor3f(1.0f, 0.0f, 0.0f);
        glLineWidth(1.0f);
        glBegin(GL_LINES);
        float vecLen = 10.0f;
        for (const auto &p : m_data)
        {
            glVertex3f(p.position.x(), p.position.y(), p.position.z());
            QVector3D end = p.position + p.normal * vecLen;
            glVertex3f(end.x(), end.y(), end.z());
        }
        glEnd();
    }
}

void OGLWidget::drawReferenceGeometry()
{
    if (m_currentType == TubeType::Round)
        drawRoundRef();
    else
        drawSquareRef();
}

void OGLWidget::drawRoundRef()
{
    glColor3f(0.0f, 0.5f, 0.8f);
    glLineWidth(1.0f);
    double radius = m_currentSize / 2.0;
    int segments = 36;
    float length = 300.0f;

    // 画圆环
    for (float x = 0; x <= length; x += 50.0f)
    {
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < segments; ++i)
        {
            double theta = 2.0 * M_PI * i / segments;
            glVertex3f(x, radius * cos(theta), radius * sin(theta));
        }
        glEnd();
    }

    // 画纵向线
    glBegin(GL_LINES);
    for (int i = 0; i < segments; i += 4)
    {
        double theta = 2.0 * M_PI * i / segments;
        float y = radius * cos(theta);
        float z = radius * sin(theta);
        glVertex3f(0, y, z);
        glVertex3f(length, y, z);
    }
    glEnd();
}

void OGLWidget::drawSquareRef()
{
    glColor3f(0.0f, 0.5f, 0.8f);
    glLineWidth(1.0f);
    double half = m_currentSize / 2.0;
    float length = 300.0f;

    // 画截面框
    for (float x = 0; x <= length; x += 50.0f)
    {
        glBegin(GL_LINE_LOOP);
        glVertex3f(x, -half, -half);
        glVertex3f(x, half, -half);
        glVertex3f(x, half, half);
        glVertex3f(x, -half, half);
        glEnd();
    }

    // 画 4 条棱线
    glBegin(GL_LINES);
    glVertex3f(0, -half, -half);
    glVertex3f(length, -half, -half);
    glVertex3f(0, half, -half);
    glVertex3f(length, half, -half);
    glVertex3f(0, half, half);
    glVertex3f(length, half, half);
    glVertex3f(0, -half, half);
    glVertex3f(length, -half, half);
    glEnd();
}

void OGLWidget::drawGrid()
{
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_LINES);
    for (int i = -200; i <= 400; i += 50)
    {
        glVertex3f(i, -100, 0);
        glVertex3f(i, 100, 0);
        glVertex3f(-200, i / 2, 0);
        glVertex3f(400, i / 2, 0);
    }
    glEnd();
}

void OGLWidget::mousePressEvent(QMouseEvent *event) { m_lastMousePos = event->pos(); }
void OGLWidget::mouseMoveEvent(QMouseEvent *event)
{
    int dx = event->pos().x() - m_lastMousePos.x();
    int dy = event->pos().y() - m_lastMousePos.y();
    if (event->buttons() & Qt::LeftButton)
    {
        m_rotationX += dy;
        m_rotationY += dx;
        update();
    }
    m_lastMousePos = event->pos();
}
void OGLWidget::wheelEvent(QWheelEvent *event)
{
    m_zoom += event->angleDelta().y() / 10.0f;
    update();
    emit zoomChanged(m_zoom);
}