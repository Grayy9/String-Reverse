#ifndef GCODELOADER_H
#define GCODELOADER_H

#include <QString>
#include <QList>
#include "GCodeStructs.h"

class GCodeLoader
{
public:
    static QList<MachinePoint> loadFile(const QString &filePath);
};

#endif // GCODELOADER_H