#pragma once
#ifndef ATN_PARSEFORMULA_H
#define ATN_PARSEFORMULA_H

#include "std/vector.h"

namespace atn {

class BaseNode;
class ParseTree;

// Formulas of a file in one block, with numbers in place of the addresses of their variables.
struct ParseFormulaBlock {
    int mSize;             // +0x00
    unsigned char* mCode;  // +0x04, the formulas one after the other
    int mVariableNum;      // +0x08
};

// Formula in the form that Calculate works out, made from a ParseTree. The names are descriptive.
class ParseFormula {
public:
    ParseFormula();   // 0x800A6F7C
    ~ParseFormula();  // 0x800A6F88

    int Set(const ParseTree* tree);  // 0x800A6FF0, 0 without a tree

    float Calculate() const { return Calculate(mCode); }  // inlined in 0x8012C6D4

    // The second one also sets the variable that the formulas of a layout use.
    static float Calculate(const unsigned char* code);                  // 0x800A6BDC
    static float Calculate(const unsigned char* code, float variable);  // 0x800A6BD4

    // Inlined in 0x80367A40 for the formulas of db::GrowthCurve; the name is that of the static function.

    // Replaces the numbers of the variables by addresses.
    static void Link(ParseFormulaBlock* block, const std::vector<float*>& variables);  // 0x800A6E8C

private:
    static void Write(unsigned char* code, const BaseNode* node, int* position);  // 0x800A693C

    unsigned char* mCode;  // +0x00, operations with their operands, ended by 0xFF
};

}  // namespace atn

#endif  // ATN_PARSEFORMULA_H
