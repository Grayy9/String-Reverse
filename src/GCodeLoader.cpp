#include "GCodeLoader.h"
#include <QFile>
#include <QTextStream>

QList<MachinePoint> GCodeLoader::loadFile(const QString &filePath)
{
    QList<MachinePoint> points;
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        return points;
    }

    QTextStream in(&file);
    double currentX = 0, currentY = 0, currentZ = 0, currentA = 0;

    while (!in.atEnd())
    {
        QString line = in.readLine().trimmed();

        // 1. 去除注释 (截断 ; 后面的内容)
        int commentIdx = line.indexOf(';');
        if (commentIdx != -1)
        {
            line = line.left(commentIdx).trimmed();
        }

        if (line.isEmpty())
            continue;

        if (line.startsWith("G0") || line.startsWith("G1") || line.startsWith("G11"))
        {
            bool hasMove = false;

            // 2. 解析数值
            auto parseVal = [&](QChar key, double &val)
            {
                int idx = line.indexOf(key);
                if (idx != -1)
                {
                    int start = idx + 1;
                    int end = start;
                    // 找到数值结束位置
                    while (end < line.length() && !line[end].isSpace())
                    {
                        end++;
                    }
                    QString numStr = line.mid(start, end - start);
                    bool ok;
                    double d = numStr.toDouble(&ok);
                    if (ok)
                    {
                        val = d;
                        return true;
                    }
                }
                return false;
            };

            if (parseVal('X', currentX))
                hasMove = true;
            if (parseVal('Y', currentY))
                hasMove = true;
            if (parseVal('Z', currentZ))
                hasMove = true;
            if (parseVal('A', currentA))
                hasMove = true;

            if (hasMove)
            {
                points.append({currentX, currentY, currentZ, currentA, true});
            }
        }
    }
    return points;
}