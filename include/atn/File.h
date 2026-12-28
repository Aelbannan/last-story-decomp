#pragma once
#ifndef ATN_FILE_H
#define ATN_FILE_H

#include "std/basic_string.h"
#include "std/vector.h"

// File name and file access helpers of namespace atn. The function names without an address are in LastWorld_tools.rso;
// the name of the original header is unknown.
namespace atn {

// Language of the text and texture files: _jp, _en, _de, _fr, _es, _it.
enum { LANG_NUM = 6 };

int GetLangType();              // 0x8006BA30, name descriptive: language number
void fn_8006BA54(int lang);     // 0x8006BA54: sets it, ignores numbers out of range
int fn_8006BA6C();              // 0x8006BA6C: the second language number (voices or fallback, not known)
void fn_8006BA74(int lang);     // 0x8006BA74: sets it
const char* GetLangTypeStr();   // 0x8006BA38: "jp", "en", ...

void fn_8006A950(char* path);            // 0x8006A950: turns \ into /
void ConvertPathChar(std::string& path);  // 0x8006A9A4: turns \ into /

bool FileExist(const char* name);                                  // 0x8006AA20
std::string fn_8006AB54(const char* name);                         // 0x8006AB54: path in the file system
std::string fn_8046CC90(const std::string& name);                  // 0x8046CC90: adds the directory of the file type
std::string FileGetExtension(const std::string& path);             // 0x8006AC08: "a/b.csv" -> "csv"
std::string& FileChangeExtension(std::string& path, const std::string& extension);  // 0x8006AD24
std::string FileGetBranchPath(const std::string& path);            // 0x8006B0C8: "a/b.csv" -> "a"
std::string FileGetLeaf(const std::string& path);                  // 0x8006B174: "a/b.csv" -> "b.csv"
std::string FileGetNameWithoutExtension(const std::string& path);  // 0x8006B2D8: "a/b.csv" -> "a/b"

// Replaces the "_xx" of a file name by the current language, "_jp" and so on.
const char* fn_8006B404(char* path);                // 0x8006B404: in place
std::string fn_8006B46C(const std::string& path);   // 0x8006B46C
std::string fn_8006B53C(const std::string& path);   // 0x8006B53C: with the second language
std::string fn_8006B594(const std::string& path);   // 0x8006B594: removes the language directory

char* FileReadBuffer(const char* name, unsigned int& size, bool direct);  // 0x8006BA8C: direct bypasses the Loader
void FileFreeBuffer(char* buffer, bool direct);                           // 0x8006BB6C

// List of file names, sizeof 0x14 (constructor 0x8006BBCC). Vtable 0x80777BC0.
class FileList {
public:
    struct WorkStr {
        int mType;          // +0x00: 1 directory, 2 file
        std::string mName;  // +0x04
    };

    FileList();           // 0x8006BBCC
    virtual ~FileList();  // slot 0 0x8006BC64

    // Inlined in the constructor and the destructor, the name is descriptive.
    void Clear() {
        mCount = 0;
        mStrings.clear();
    }
    int fn_8006BD78(const char* format, ...);          // 0x8006BD78: adds a name, returns the count
    int fn_8006C300(const char* name, int ignoreCase);  // 0x8006C300: index of the first name that contains it, or -1

    const char* GetName(int index) const { return mStrings[index].mName.c_str(); }  // 0x8046D19C, name descriptive

    int mCount;                       // +0x04
    std::vector<WorkStr> mStrings;    // +0x08
};

int GetFileList(FileList& list, const char* path, const char* extension, unsigned int flags);  // 0x8006C3F0

}  // namespace atn

#endif  // ATN_FILE_H
