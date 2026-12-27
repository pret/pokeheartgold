#include "field/resource_heap.h"

#include "constants/heap.h"

#include "filesystem.h"
#include "heap.h"

#define RESOURCE_HEAP_ITEM_HEADER_INVALID_ID 0

static void *ResourceHeap_AllocItemData(ResourceHeap *resourceHeap, u32 size, BOOL allocAtEnd);
static void FreeHeapItemData(void *itemData);
static ResourceHeapItemHeader *ResourceHeap_FindItem(ResourceHeap *resourceHeap, u32 id);
static ResourceHeapItemHeader *ResourceHeap_FindFreeItem(ResourceHeap *resourceHeap);
static void ResourceHeapItemHeader_Init(ResourceHeapItemHeader *item, u32 id, void *data);
static void ResourceHeapItemHeader_Reset(ResourceHeapItemHeader *item);

ResourceHeap *ResourceHeap_New(enum HeapID parentHeapID, enum HeapID heapID, u32 itemPoolSize, u32 itemCount) {
    u32 itemHeadersSize = sizeof(ResourceHeapItemHeader) * itemCount;
    u32 heapSize = itemPoolSize + itemHeadersSize + sizeof(ResourceHeap);

    BOOL heapCreated = Heap_Create(parentHeapID, heapID, heapSize);
    GF_ASSERT(heapCreated == TRUE);

    itemPoolSize = heapSize - itemPoolSize;
    ResourceHeap *resourceHeap = Heap_Alloc(heapID, itemPoolSize);

    GF_ASSERT(resourceHeap != NULL);
    memset(resourceHeap, 0, itemPoolSize);

    resourceHeap->parentHeapID = parentHeapID;
    resourceHeap->heapID = heapID;
    resourceHeap->itemCount = itemCount;
    resourceHeap->heapSize = heapSize;
    resourceHeap->itemHeadersSize = itemHeadersSize;
    resourceHeap->items = (void *)((u32)resourceHeap + sizeof(ResourceHeap));

    return resourceHeap;
}

void ResourceHeap_Free(ResourceHeap *resourceHeap) {
    u32 itemCount = resourceHeap->itemCount;
    ResourceHeapItemHeader *iteratedItem = resourceHeap->items;

    while (itemCount) {
        if (iteratedItem->data != NULL) {
            ResourceHeap_FreeItem(resourceHeap, iteratedItem->id);
        }

        itemCount--;
        iteratedItem++;
    }

    enum HeapID heapID = resourceHeap->heapID;

    Heap_Free(resourceHeap);
    Heap_Destroy(heapID);
}

void *ResourceHeap_AllocItem(ResourceHeap *resourceHeap, u32 id, u32 dataSize, BOOL allocAtEnd) {
    ResourceHeapItemHeader *item = ResourceHeap_FindFreeItem(resourceHeap);
    GF_ASSERT(item != NULL);

    void *data = ResourceHeap_AllocItemData(resourceHeap, dataSize, allocAtEnd);

    ResourceHeapItemHeader_Init(item, id, data);
    return data;
}

void ResourceHeap_FreeItem(ResourceHeap *resourceHeap, u32 id) {
    ResourceHeapItemHeader *item = ResourceHeap_FindItem(resourceHeap, id);
    GF_ASSERT(item != NULL);

    FreeHeapItemData(item->data);
    ResourceHeapItemHeader_Reset(item);
}

void *ResourceHeap_GetItemData(ResourceHeap *resourceHeap, u32 id) {
    ResourceHeapItemHeader *item = ResourceHeap_FindItem(resourceHeap, id);

    GF_ASSERT(item != NULL);
    return item->data;
}

BOOL ResourceHeap_HasItem(ResourceHeap *resourceHeap, u32 id) {
    ResourceHeapItemHeader *item = ResourceHeap_FindItem(resourceHeap, id);
    return item != NULL;
}

void *ResourceHeap_LoadMemberFromNARC(ResourceHeap *resourceHeap, u32 id, NARC *narc, u32 memberIndex, BOOL allocAtEnd) {
    u32 memberSize = NARC_GetMemberSize(narc, memberIndex);
    void *buffer = ResourceHeap_AllocItem(resourceHeap, id, memberSize, allocAtEnd);

    NARC_ReadWholeMember(narc, memberIndex, buffer);
    return buffer;
}

static void *ResourceHeap_AllocItemData(ResourceHeap *resourceHeap, u32 size, BOOL allocAtEnd) {
    void *data;

    if (allocAtEnd == FALSE) {
        data = Heap_Alloc(resourceHeap->heapID, size);
    } else {
        data = Heap_AllocAtEnd(resourceHeap->heapID, size);
    }

    GF_ASSERT(data != NULL);
    return data;
}

static void FreeHeapItemData(void *itemData) {
    Heap_Free(itemData);
}

static ResourceHeapItemHeader *ResourceHeap_FindItem(ResourceHeap *resourceHeap, u32 id) {
    u32 itemCount = resourceHeap->itemCount;
    ResourceHeapItemHeader *iteratedItem = resourceHeap->items;

    while (itemCount) {
        if (iteratedItem->data != NULL && iteratedItem->id == id) {
            return iteratedItem;
        }

        iteratedItem++;
        itemCount--;
    }

    return NULL;
}

static ResourceHeapItemHeader *ResourceHeap_FindFreeItem(ResourceHeap *resourceHeap) {
    u32 itemCount = resourceHeap->itemCount;
    ResourceHeapItemHeader *iteratedItem = resourceHeap->items;

    while (itemCount) {
        if (iteratedItem->data == NULL) {
            return iteratedItem;
        }

        iteratedItem++;
        itemCount--;
    }

    return NULL;
}

static void ResourceHeapItemHeader_Init(ResourceHeapItemHeader *item, u32 id, void *data) {
    item->data = data;
    item->id = id;
}

static void ResourceHeapItemHeader_Reset(ResourceHeapItemHeader *item) {
    item->data = NULL;
    item->id = RESOURCE_HEAP_ITEM_HEADER_INVALID_ID;
}
