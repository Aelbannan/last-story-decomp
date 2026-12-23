#pragma once
#ifndef ATN_PARSETREE_H
#define ATN_PARSETREE_H

namespace atn {

class BaseNode;
class ValueNode;
class VariableNode;

// Tree of a parsed formula. sizeof 0x18, constructor 0x800A5D14, primary vtable 0x80778B20. The names of the
// methods are descriptive.
class ParseTree {
public:
    ParseTree();
    virtual ~ParseTree();                            // slot 0, 0x800A5D6C
    virtual BaseNode* CreateLeaf(const char* text);  // slot 1, 0x800A67D4: a number; derived classes add names

    BaseNode* GetRoot() const { return mRoot; }
    int GetOperatorNum() const { return mOperatorNum; }
    int Parse(const char* text);  // 0x800A5E00, 0 if the formula is not valid

protected:
    ValueNode* CreateValue();        // 0x800A686C: 0
    VariableNode* CreateVariable();  // 0x800A68D4: without a variable

private:
    int fn_800A5F18(const char* text, int* error, int* operatorNum);  // 0x800A5F18: checks and counts, 0 if not valid
    BaseNode* fn_800A6198(const char* text, int length);              // 0x800A6198: builds the node of a part

    BaseNode* mRoot;                // +0x04
    unsigned char* mNodeBuffer;     // +0x08: owned, 0x18 bytes per operator (0x800A5E00)
    unsigned int mValueBuffer[2];   // +0x0C: place of the node of a formula without operators (0x800A67D4)
    int mOperatorNum;               // +0x14
};

}  // namespace atn

#endif  // ATN_PARSETREE_H
