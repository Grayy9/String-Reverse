#ifndef WORKPIECECALCULATOR_H
#define WORKPIECECALCULATOR_H

#include "GCodeStructs.h"
#include <QList>

class WorkpieceCalculator
{
public:
    static QList<WorkpiecePoint> calculate(const QList<MachinePoint> &machinePoints, TubeType type, double size);

private:
    static QList<WorkpiecePoint> calculateRound(const QList<MachinePoint> &points, double diameter);
    static QList<WorkpiecePoint> calculateSquare(const QList<MachinePoint> &points, double sideLength);
};

#endif // WORKPIECECALCULATOR_H