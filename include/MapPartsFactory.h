#pragma once
#ifndef MAPPARTSFACTORY_H
#define MAPPARTSFACTORY_H

class MapPartsBase;

namespace atn {
class CsvTab;
class Task;
}  // namespace atn

// The name of the header is descriptive.
int fn_80496A28(const char* cell);  // 0x80496A28: part type of the first cell of a line, -1 if unknown
MapPartsBase* fn_80496B3C(atn::Task* parent, const char* cell, atn::CsvTab& csv);  // 0x80496B3C: creates the part

#endif  // MAPPARTSFACTORY_H
