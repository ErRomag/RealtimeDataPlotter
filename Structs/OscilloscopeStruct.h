#ifndef OSCILLOSCOPESTRUCT_H
#define OSCILLOSCOPESTRUCT_H

#include <QtGlobal>

struct OscilloscopeInfo
{
    OscilloscopeInfo() : time(0), voltage(0) {}

    quint32 time;
    qint64 voltage;
}__attribute__ ((packed));

#endif // OSCILLOSCOPESTRUCT_H
