#include "atn/Unk800E0CF0.h"

#include "std/sstream.h"
#include "std/vector.h"

namespace atn {

// Removed by the linker: the classes and functions from here to the constructor of Unk800E0CF0. Reconstructed from the
// strings at 0x80735164 ("&lt;" "&gt;" "=\"" "\"" "\t" "<!--" "-->" "" "/>" "</" and that of a vector that grows) and the
// weak functions 0x800E0A64-0x800E0C8C and 0x800E19AC (setstate, size() and empty() of a vector of pointers, the parts of
// a string stream, a string copy); the names and bodies are not proven. XmlNode, XmlElement, XmlAttribute, AddAttribute,
// AddChildNode, GetType, GetName, GetValue and GetChildNodes are names of LastWorld_tools.rso, the others are descriptive.
class XmlNode {
public:
    enum Type { TYPE_ELEMENT, TYPE_COMMENT };

    explicit XmlNode(Type type) : mType(type) {}
    virtual ~XmlNode() {}

    Type GetType() const { return mType; }

private:
    Type mType;
};

class XmlAttribute {
public:
    XmlAttribute(const char* name, const std::string& value) : mName(name), mValue(value) {}
    virtual ~XmlAttribute() {}

    const char* GetName() const { return mName.c_str(); }
    const std::string& GetValue() const { return mValue; }

private:
    std::string mName;
    std::string mValue;
};

class XmlComment : public XmlNode {
public:
    explicit XmlComment(const char* text) : XmlNode(TYPE_COMMENT), mText(text) {}

    const char* GetText() const { return mText.c_str(); }

private:
    std::string mText;
};

class XmlElement : public XmlNode {
public:
    explicit XmlElement(const char* name) : XmlNode(TYPE_ELEMENT), mName(name) {}

    const char* GetName() const { return mName.c_str(); }
    const std::string& GetText() const { return mText; }
    const std::vector<XmlAttribute*>& GetAttributes() const { return mAttributes; }
    const std::vector<XmlNode*>& GetChildNodes() const { return mChildNodes; }
    void AddAttribute(XmlAttribute* attribute);
    void AddChildNode(XmlNode* node);

private:
    std::string mName;
    std::string mText;
    std::vector<XmlAttribute*> mAttributes;
    std::vector<XmlNode*> mChildNodes;
};

// Writes the nodes as text into a string stream.
class XmlWriter {
public:
    XmlWriter();
    ~XmlWriter();
    void Write(const XmlNode* node, int depth);

private:
    static std::string Escape(std::string text);
    void WriteAttribute(const XmlAttribute* attribute);

    std::ostringstream mStream;
};

std::string XmlWriter::Escape(std::string text) {
    std::string result;
    for (const char* p = text.c_str(); *p != '\0'; p++) {
        if (*p == '<') {
            result += "&lt;";
        } else if (*p == '>') {
            result += "&gt;";
        } else {
            result += *p;
        }
    }
    return result;
}

void XmlWriter::WriteAttribute(const XmlAttribute* attribute) {
    mStream << ' ' << attribute->GetName();
    mStream << "=\"" << Escape(attribute->GetValue());
    mStream << "\"";
}

void XmlWriter::Write(const XmlNode* node, int depth) {
    for (int i = 0; i < depth; i++) {
        mStream << "\t";
    }
    if (node->GetType() == XmlNode::TYPE_COMMENT) {
        mStream << "<!--";
        mStream << ((const XmlComment*)node)->GetText();
        mStream << "-->";
        mStream << '\n';
        return;
    }

    const XmlElement* element = (const XmlElement*)node;
    mStream << '<' << element->GetName();
    for (unsigned int i = 0; i < element->GetAttributes().size(); i++) {
        WriteAttribute(element->GetAttributes()[i]);
    }
    if (element->GetChildNodes().empty() && element->GetText() == "") {
        mStream << "/>";
        mStream << '\n';
        return;
    }
    mStream << '>' << Escape(element->GetText()) << '\n';
    for (unsigned int i = 0; i < element->GetChildNodes().size(); i++) {
        Write(element->GetChildNodes()[i], depth + 1);
    }
    for (int i = 0; i < depth; i++) {
        mStream << "\t";
    }
    mStream << "</" << element->GetName();
    mStream << '>' << '\n';
}

XmlWriter::XmlWriter() {}

XmlWriter::~XmlWriter() {}

void XmlElement::AddAttribute(XmlAttribute* attribute) {
    mAttributes.push_back(attribute);
}

void XmlElement::AddChildNode(XmlNode* node) {
    mChildNodes.push_back(node);
}

Unk800E0CF0::Unk800E0CF0(const char* text, unsigned int size)
    : mText(text), mSize(size), mPos(0), mType(TYPE_NONE), mIsEmpty(0) {
    fn_800E1374();
}

bool Unk800E0CF0::fn_800E0D54() const {
    return mPos < mSize;
}

void Unk800E0CF0::fn_800E0D70() {
    mIsEmpty = 0;
    switch (mType) {
        case TYPE_ELEMENT:
            while (mPos < mSize) {
                if (mText[mPos] == '>') {
                    mPos++;
                    break;
                }
                if (mText[mPos] == '/' && mText[mPos + 1] == '>') {
                    mIsEmpty = 1;
                    mPos += 2;
                    break;
                }
                Skip();
            }
            break;
        case TYPE_COMMENT:
            while (mPos < mSize) {
                if (mText[mPos] == '>') {
                    mPos++;
                    break;
                }
                Skip();
            }
            break;
        case TYPE_END_ELEMENT:
        case TYPE_TEXT:
            while (mPos < mSize) {
                if (mText[mPos] == '<') {
                    break;
                }
                Skip();
            }
            break;
    }

    if (mIsEmpty) {
        mType = TYPE_END_ELEMENT;
        return;
    }
    if (mText[mPos] == '<') {
        if (mText[mPos + 1] == '/') {
            mType = TYPE_END_ELEMENT;
            mPos += 2;
            return;
        }
        if (mText[mPos + 1] == '-' && mText[mPos + 2] == '-') {
            mType = TYPE_COMMENT;
            mPos += 3;
            return;
        }
        mType = TYPE_ELEMENT;
        mPos++;
        return;
    }
    if (mType == TYPE_ELEMENT) {
        mType = TYPE_TEXT;
        return;
    }
    mType = TYPE_NONE;
}

const std::string& Unk800E0CF0::fn_800E0F84() {
    if (mIsEmpty) {
        return mName;
    }
    mBuffer.clear();
    for (unsigned int pos = mPos; pos < mSize; pos++) {
        if (IsSpace(mText[pos]) || mText[pos] == '>') {
            break;
        }
        mBuffer += mText[pos];
        if (IsLead(mText[pos])) {
            mBuffer += mText[++pos];
        }
    }
    mResult = mBuffer.c_str();
    mName = mResult;
    return mResult;
}

const std::string& Unk800E0CF0::fn_800E114C(int no) {
    mBuffer.clear();
    if (mType != TYPE_ELEMENT) {
        mResult.clear();
        return mResult;
    }

    unsigned int pos = mPos;
    while (pos < mSize) {
        if (IsSpace(mText[pos]) || mText[pos] == '>') {
            break;
        }
        if (IsLead(mText[pos])) {
            pos++;
        }
        pos++;
    }

    int count = 0;
    bool quoted = false;
    for (; pos < mSize; pos++) {
        if (mText[pos] == '>') {
            break;
        }
        if (!quoted && IsSpace(mText[pos])) {
            continue;
        }
        if (mText[pos] == '"') {
            quoted = !quoted;
            if (!quoted) {
                count++;
            }
        } else if (quoted && no == count) {
            mBuffer += mText[pos];
            if (IsLead(mText[pos])) {
                mBuffer += mText[++pos];
            }
        }
        if (no < count) {
            break;
        }
    }
    mResult = mBuffer.c_str();
    return mResult;
}

void Unk800E0CF0::fn_800E1374() {
    while (true) {
        while (mPos < mSize) {
            if (!IsSpace(mText[mPos])) {
                break;
            }
            Skip();
        }
        if (mPos >= mSize) {
            return;
        }
        if (mText[mPos] != '<') {
            return;
        }
        if (mText[mPos + 1] != '?' && mText[mPos + 1] != '!') {
            return;
        }
        mPos += 3;
        while (mPos < mSize) {
            if ((mText[mPos - 1] == '?' || mText[mPos - 1] == '!') && mText[mPos] == '>') {
                mPos++;
                break;
            }
            Skip();
        }
    }
}

}  // namespace atn
