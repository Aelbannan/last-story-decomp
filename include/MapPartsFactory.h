#pragma once
#ifndef MAPPARTSFACTORY_H
#define MAPPARTSFACTORY_H

class MapPartsBase;

namespace atn {
class CsvTab;
class Task;
}  // namespace atn

// The name of the header is descriptive.
int GetPartType(const char* cell);  // 0x80496A28, name descriptive: part type of the first cell of a line, -1 if unknown
MapPartsBase* CreatePart(atn::Task* parent, const char* cell, atn::CsvTab& csv);  // 0x80496B3C, name descriptive: creates the part

#endif  // MAPPARTSFACTORY_H
