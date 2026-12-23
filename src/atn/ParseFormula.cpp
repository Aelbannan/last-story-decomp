#include "atn/ParseFormula.h"

#include "MemoryTag.h"
#include "atn/OperatorNode.h"
#include "atn/ParseTree.h"
#include "atn/ValueNode.h"
#include "atn/VariableNode.h"

#include <math.h>
#include <string.h>

namespace atn {

// Operations of a formula. A value and a variable are followed by four bytes.
enum {
    CODE_VALUE = 0,
    CODE_VARIABLE = 1,
    CODE_ADD = 2,
    CODE_SUB = 3,
    CODE_MUL = 4,
    CODE_DIV = 5,
    CODE_MAX = 6,
    CODE_MIN = 7,
    CODE_POW = 8,
    CODE_MOD = 9,
    CODE_INT = 16,
    CODE_END = 0xFF
};

static float sVariable;

void ParseFormula::Write(unsigned char* code, const BaseNode* node, int* position) {
    if (node == 0) {
        return;
    }

    int type = const_cast<BaseNode*>(node)->GetType();
    if (type == 1) {
        code[(*position)++] = CODE_VALUE;
        memcpy(&code[*position], &static_cast<const ValueNode*>(node)->GetValue(), sizeof(float));
        *position += 4;
    } else if (type == 2) {
        code[(*position)++] = CODE_VARIABLE;
        float* variable = static_cast<const VariableNode*>(node)->GetVariable();
        if ((unsigned int)variable == 0xFFFFFFFF) {
            *(float**)&code[*position] = &sVariable;
        } else {
            *(float**)&code[*position] = variable;
        }
        *position += 4;
    } else if (type == 3) {
        const OperatorNode* op = static_cast<const OperatorNode*>(node);
        if (op->GetLeft() == 0) {
            code[(*position)++] = CODE_VALUE;
            float zero = 0.0f;
            memcpy(&code[*position], &zero, sizeof(float));
            *position += 4;
        } else {
            Write(code, op->GetLeft(), position);
        }
        Write(code, op->GetRight(), position);
        switch (op->GetOperator()) {
        case '+':
            code[(*position)++] = CODE_ADD;
            break;
        case '-':
            code[(*position)++] = CODE_SUB;
            break;
        case '*':
            code[(*position)++] = CODE_MUL;
            break;
        case '/':
            code[(*position)++] = CODE_DIV;
            break;
        case 'm':
            code[(*position)++] = CODE_MOD;
            break;
        case 'x':
            code[(*position)++] = CODE_MAX;
            break;
        case 'n':
            code[(*position)++] = CODE_MIN;
            break;
        case 'p':
            code[(*position)++] = CODE_POW;
            break;
        case 'i':
            code[(*position)++] = CODE_INT;
            break;
        }
    }
}

float ParseFormula::Calculate(const unsigned char* code, float variable) {
    sVariable = variable;
    return Calculate(code);
}

float ParseFormula::Calculate(const unsigned char* code) {
    float stack[32];
    int num = 0;

    stack[0] = 0.0f;
    while (*code != CODE_END) {
        switch (*code) {
        case CODE_VALUE: {
            float value = 0.0f;
            memcpy(&value, code + 1, sizeof(float));
            stack[num] = value;
            code += 5;
            num++;
            break;
        }
        case CODE_VARIABLE: {
            const float* variable = *(const float* const*)(code + 1);
            if (variable != 0) {
                stack[num] = *variable;
                num++;
            } else {
                stack[num] = 0.0f;
                num++;
            }
            code += 5;
            break;
        }
        case CODE_ADD:
            code++;
            stack[num - 2] = stack[num - 2] + stack[num - 1];
            num--;
            break;
        case CODE_SUB:
            code++;
            stack[num - 2] = stack[num - 2] - stack[num - 1];
            num--;
            break;
        case CODE_MUL:
            code++;
            stack[num - 2] = stack[num - 2] * stack[num - 1];
            num--;
            break;
        case CODE_DIV:
            code++;
            stack[num - 2] = stack[num - 2] / stack[num - 1];
            num--;
            break;
        case CODE_MOD:
            code++;
            stack[num - 2] = (int)stack[num - 2] % (int)stack[num - 1];
            num--;
            break;
        case CODE_MAX:
            code++;
            stack[num - 2] = stack[num - 2] > stack[num - 1] ? stack[num - 2] : stack[num - 1];
            num--;
            break;
        case CODE_MIN:
            code++;
            stack[num - 2] = stack[num - 2] < stack[num - 1] ? stack[num - 2] : stack[num - 1];
            num--;
            break;
        case CODE_POW:
            code++;
            stack[num - 2] = pow(stack[num - 2], stack[num - 1]);
            num--;
            break;
        case CODE_INT:
            code++;
            stack[num - 2] = floor(stack[num - 2]);
            num--;
            break;
        }
    }
    return stack[0];
}

void ParseFormula::Link(SimpleArray<unsigned char>* formulas, const std::vector<float*>& variables) {
    if (formulas->size() == 0) {
        return;
    }

    unsigned char* code = formulas->GetData();
    while (code < formulas->GetData() + formulas->size()) {
        while (*code != CODE_END) {
            switch (*code) {
            case CODE_VALUE:
                code += 5;
                break;
            case CODE_VARIABLE: {
                unsigned char* operand = code + 1;
                unsigned int number;
                memcpy(&number, operand, sizeof(number));
                if (number != 0) {
                    if (number == 0xFFFFFFFF) {
                        *(float**)operand = &sVariable;
                    } else {
                        *(float**)operand = variables[number - 1];
                    }
                }
                code += 5;
                break;
            }
            case CODE_ADD:
            case CODE_SUB:
            case CODE_MUL:
            case CODE_DIV:
            case CODE_MAX:
            case CODE_MIN:
            case CODE_POW:
            case CODE_MOD:
            case CODE_INT:
                code++;
                break;
            }
        }
        code++;
    }
}

ParseFormula::ParseFormula() : mCode(0) {}

ParseFormula::~ParseFormula() {
    if (mCode != 0) {
        delete[] mCode;
        mCode = 0;
    }
}

int ParseFormula::Set(const ParseTree* tree) {
    if (tree == 0 || tree->GetRoot() == 0) {
        return 0;
    }

    if (mCode != 0) {
        delete[] mCode;
        mCode = 0;
    }

    // One byte per operator, five per operand and one for the end, made even.
    int size = tree->GetOperatorNum() + (tree->GetOperatorNum() + 1) * 5 + 1;
    if (size % 2 == 1) {
        size++;
    }
    mCode = new (MEMORY_TAG_8, "", "", 0) unsigned char[size];

    unsigned char* code = mCode;
    int position = 0;
    Write(code, tree->GetRoot(), &position);
    code[position++] = CODE_END;
    if (position % 2 == 1) {
        position++;
    }
    return 1;
}

}  // namespace atn
