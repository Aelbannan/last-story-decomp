#pragma once
#ifndef MAPPARTSCOMMON_H
#define MAPPARTSCOMMON_H

template <typename T>
inline T* operator new(unsigned long, T* p) {
    return p;
}

#endif  // MAPPARTSCOMMON_H
