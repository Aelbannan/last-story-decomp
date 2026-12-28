// Memory for the Wi-Fi libraries. The file has the name that the game gives to the heap ("DwcAllocator").
#include "atn/net/DwcAllocator.h"

#include "MP/ManagerMP.h"
#include "MemoryTag.h"
#include "atn/DLAllocator.h"
#include "atn/MemoryManager.h"

static const unsigned int HEAP_SIZE = 0x100000;

static atn::DLAllocator* sUnk8087F878;

void CreateDwcHeap() {
    atn::MemoryManager::Instance()->SetUseMutex(1);
    sUnk8087F878 = new (MEMORY_TAG_5, "", "", 0) atn::DLAllocator;
    sUnk8087F878->Init(
        atn::MemoryManager::Instance()->AllocFromMem2(HEAP_SIZE, 32, MEMORY_TAG_5, "", "", 0, 0),
        HEAP_SIZE, "DwcAllocator");
}

void DeleteDwcHeap() {
    atn::MemoryManager::Instance()->SetUseMutex(0);
    unsigned char* heap = sUnk8087F878->GetBegin();
    atn::MemoryManager::Instance()->Free(heap);
    delete sUnk8087F878;
    sUnk8087F878 = 0;
}

// The next two are for DWC.
void* AllocDwc(int name, u32 size, int align) {
    gNetManager->Lock();
    unsigned char* block = sUnk8087F878->Alloc(size, align, MEMORY_TAG_5, "DWCAlloc");
    gNetManager->Unlock();
    if (block == 0) {
        block = atn::MemoryManager::Instance()->AllocFromMem2(size, align, MEMORY_TAG_5, "", "", 0, 0);
    }
    return block;
}

void FreeDwc(int name, void* buffer, u32 size) {
    unsigned char* block = static_cast<unsigned char*>(buffer);
    if (block != 0) {
        if (sUnk8087F878->Contains(block)) {
            gNetManager->Lock();
            sUnk8087F878->Free(block);
            gNetManager->Unlock();
        } else {
            atn::MemoryManager::Instance()->Free(block);
        }
    }
}

// The next two are for the sockets.
void* AllocSocket(u32 name, s32 size) {
    gNetManager->Lock();
    unsigned char* block = sUnk8087F878->Alloc(size, 32, MEMORY_TAG_5, "DWCAlloc");
    gNetManager->Unlock();
    if (block == 0) {
        block = atn::MemoryManager::Instance()->AllocFromMem2(size, 32, MEMORY_TAG_5, "", "", 0, 0);
    }
    return block;
}

void FreeSocket(u32 name, void* buffer, s32 size) {
    unsigned char* block = static_cast<unsigned char*>(buffer);
    if (block != 0) {
        if (sUnk8087F878->Contains(block)) {
            gNetManager->Lock();
            sUnk8087F878->Free(block);
            gNetManager->Unlock();
        } else {
            atn::MemoryManager::Instance()->Free(block);
        }
    }
}
