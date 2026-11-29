#ifndef POKEHEARTGOLD_RESOURCE_HEAP_H
#define POKEHEARTGOLD_RESOURCE_HEAP_H

#include "filesystem.h"
#include "heap.h"

typedef struct ResourceHeapItemHeader {
    void *data;
    u32 id;
} ResourceHeapItemHeader;

typedef struct ResourceHeap {
    enum HeapID parentHeapID;
    enum HeapID heapID;
    u32 itemCount;
    u32 heapSize;
    u32 itemHeadersSize;
    ResourceHeapItemHeader *items;
} ResourceHeap;

ResourceHeap *ResourceHeap_New(enum HeapID parentHeapID, enum HeapID heapID, u32 itemPoolSize, u32 itemCount);
void ResourceHeap_Free(ResourceHeap *resourceHeap);
void *ResourceHeap_AllocItem(ResourceHeap *resourceHeap, u32 id, u32 dataSize, BOOL allocAtEnd);
void ResourceHeap_FreeItem(ResourceHeap *resourceHeap, u32 id);
void *ResourceHeap_GetItemData(ResourceHeap *resourceHeap, u32 id);
BOOL ResourceHeap_HasItem(ResourceHeap *resourceHeap, u32 id);
void *ResourceHeap_LoadMemberFromNARC(ResourceHeap *resourceHeap, u32 id, NARC *narc, u32 memberIndex, BOOL allocAtEnd);

#endif // POKEHEARTGOLD_RESOURCE_HEAP_H
