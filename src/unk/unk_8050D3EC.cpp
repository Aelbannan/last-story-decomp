// Memory for the Wi-Fi libraries. The original name of the file is unknown.
#include "MP/ManagerMP.h"
#include "MemoryTag.h"
#include "atn/DLAllocator.h"
#include "atn/MemoryManager.h"

extern "C" {
void fn_8050D3EC();
void fn_8050D488();
unsigned char* fn_8050D504(int name, unsigned long size, int align);
void fn_8050D5BC(int name, unsigned char* block, unsigned long size);
unsigned char* fn_8050D680(unsigned long name, long size);
void fn_8050D72C(unsigned long name, unsigned char* block, long size);
}

static const unsigned int HEAP_SIZE = 0x100000;

static atn::DLAllocator* sUnk8087F878;

void fn_8050D3EC() {
    atn::MemoryManager::Instance()->SetUseMutex(1);
    sUnk8087F878 = new (MEMORY_TAG_5, "", "", 0) atn::DLAllocator;
    sUnk8087F878->Init(
        atn::MemoryManager::Instance()->AllocFromMem2(HEAP_SIZE, 32, MEMORY_TAG_5, "", "", 0, 0),
        HEAP_SIZE, "DwcAllocator");
}

void fn_8050D488() {
    atn::MemoryManager::Instance()->SetUseMutex(0);
    unsigned char* heap = sUnk8087F878->GetBegin();
    atn::MemoryManager::Instance()->Free(heap);
    delete sUnk8087F878;
    sUnk8087F878 = 0;
}

// The next two are for DWC.
unsigned char* fn_8050D504(int name, unsigned long size, int align) {
    lbl_8087F628->fn_80509A8C();
    unsigned char* block = sUnk8087F878->Alloc(size, align, MEMORY_TAG_5, "DWCAlloc");
    lbl_8087F628->fn_80509A94();
    if (block == 0) {
        block = atn::MemoryManager::Instance()->AllocFromMem2(size, align, MEMORY_TAG_5, "", "", 0, 0);
    }
    return block;
}

void fn_8050D5BC(int name, unsigned char* block, unsigned long size) {
    if (block != 0) {
        if (sUnk8087F878->Contains(block)) {
            lbl_8087F628->fn_80509A8C();
            sUnk8087F878->Free(block);
            lbl_8087F628->fn_80509A94();
        } else {
            atn::MemoryManager::Instance()->Free(block);
        }
    }
}

// The next two are for the sockets.
unsigned char* fn_8050D680(unsigned long name, long size) {
    lbl_8087F628->fn_80509A8C();
    unsigned char* block = sUnk8087F878->Alloc(size, 32, MEMORY_TAG_5, "DWCAlloc");
    lbl_8087F628->fn_80509A94();
    if (block == 0) {
        block = atn::MemoryManager::Instance()->AllocFromMem2(size, 32, MEMORY_TAG_5, "", "", 0, 0);
    }
    return block;
}

void fn_8050D72C(unsigned long name, unsigned char* block, long size) {
    if (block != 0) {
        if (sUnk8087F878->Contains(block)) {
            lbl_8087F628->fn_80509A8C();
            sUnk8087F878->Free(block);
            lbl_8087F628->fn_80509A94();
        } else {
            atn::MemoryManager::Instance()->Free(block);
        }
    }
}
