#include "WorkpieceCalculator.h"
#include <QtMath>
#include <algorithm>
#include <cmath>

QList<WorkpiecePoint> WorkpieceCalculator::calculate(const QList<MachinePoint> &machinePoints, TubeType type, double size)
{
    if (type == TubeType::Round)
    {
        return calculateRound(machinePoints, size);
    }
    else
    {
        return calculateSquare(machinePoints, size);
    }
}

// 圆管算法
// 逻辑：极坐标 -> 笛卡尔坐标转换
// Y = R * cos(A)
// Z = R * sin(A)
QList<WorkpiecePoint> WorkpieceCalculator::calculateRound(const QList<MachinePoint> &points, double diameter)
{
    QList<WorkpiecePoint> result;

    double radius = diameter / 2.0;

    for (const auto &mp : points)
    {
        WorkpiecePoint wp;

        // 1. 角度转弧度
        double thetaRad = qDegreesToRadians(mp.a);

        // 2. 坐标反算
        double y_cart = radius * cos(thetaRad);
        double z_cart = radius * sin(thetaRad);

        // 3. 计算切割向量
        // 对于标准圆管，法向量始终从圆心指向表面 (0, cos, sin)
        QVector3D normalVec(0.0f, (float)cos(thetaRad), (float)sin(thetaRad));

        wp.position = QVector3D(mp.x, y_cart, z_cart);
        wp.normal = normalVec.normalized();

        result.append(wp);
    }
    return result;
}

// 方管算法
QList<WorkpiecePoint> WorkpieceCalculator::calculateSquare(const QList<MachinePoint> &points, double sideLength)
{
    QList<WorkpiecePoint> result;
    double halfSize = sideLength / 2.0;

    for (const auto &mp : points)
    {
        WorkpiecePoint wp;
        double thetaRad = qDegreesToRadians(mp.a);

        // 方管的核心：半径 R 是随角度变化的
        double absCos = std::abs(cos(thetaRad));
        double absSin = std::abs(sin(thetaRad));
        double maxVal = std::max(absCos, absSin);

        if (maxVal < 1e-9)
            maxVal = 1.0;

        double r = halfSize / maxVal;

        double y_cart = r * cos(thetaRad);
        double z_cart = r * sin(thetaRad);

        // 方管法向量：根据角度判断点落在哪个面上，法向量垂直于该平面
        QVector3D normalVec;
        if (absCos > absSin)
        {
            // 左右面 (Y轴主导)
            normalVec = QVector3D(0.0f, (cos(thetaRad) > 0 ? 1.0f : -1.0f), 0.0f);
        }
        else
        {
            // 上下面 (Z轴主导)
            normalVec = QVector3D(0.0f, 0.0f, (sin(thetaRad) > 0 ? 1.0f : -1.0f));
        }

        wp.position = QVector3D(mp.x, y_cart, z_cart);
        wp.normal = normalVec.normalized();
        result.append(wp);
    }
    return result;
}