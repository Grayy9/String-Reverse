#ifndef GCODESTRUCTS_H
#define GCODESTRUCTS_H

#include <QVector3D>

enum class TubeType
{
    Round,
    Square
};

struct MachinePoint
{
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
    double a = 0.0;
    bool valid = false;
};

struct WorkpiecePoint
{
    QVector3D position;
    QVector3D normal;
};

#endif // GCODESTRUCTS_H