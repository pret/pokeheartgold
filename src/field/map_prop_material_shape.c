#include "field/map_prop_material_shape.h"

#include "global.h"

#include "heap.h"

MapPropMaterialShape *MapPropMaterialShape_Alloc(void) {
    MapPropMaterialShape *mapPropMaterialShape = Heap_Alloc(HEAP_ID_FIELD1, sizeof(MapPropMaterialShape));
    GF_ASSERT(mapPropMaterialShape != NULL);

    return mapPropMaterialShape;
}

void MapPropMaterialShape_Load(const char *path, MapPropMaterialShape *mapPropMaterialShape) {
    FSFile file;
    FS_InitFile(&file);

    if (FS_OpenFile(&file, path)) {
        u16 idsLocatorsCount;
        int readLength = FS_ReadFile(&file, &idsLocatorsCount, 2);
        GF_ASSERT(readLength >= 0);

        u16 idsCount;
        readLength = FS_ReadFile(&file, &idsCount, 2);
        GF_ASSERT(readLength >= 0);

        int idsLocatorsSize = sizeof(MapPropMaterialShapeIDsLocator) * idsLocatorsCount;
        int idsSize = sizeof(MapPropMaterialShapeIDs) * idsCount;

        mapPropMaterialShape->idsLocators = Heap_Alloc(HEAP_ID_FIELD1, idsLocatorsSize);
        GF_ASSERT(mapPropMaterialShape->idsLocators != NULL);

        mapPropMaterialShape->ids = Heap_Alloc(HEAP_ID_FIELD1, idsSize);
        GF_ASSERT(mapPropMaterialShape->ids != NULL);

        readLength = FS_ReadFile(&file, mapPropMaterialShape->idsLocators, idsLocatorsSize);
        GF_ASSERT(readLength >= 0);

        readLength = FS_ReadFile(&file, mapPropMaterialShape->ids, idsSize);
        GF_ASSERT(readLength >= 0);

        FS_CloseFile(&file);
    } else {
        GF_ASSERT(FALSE);
    }
}

void MapPropMaterialShape_Free(MapPropMaterialShape *mapPropMaterialShape) {
    Heap_Free(mapPropMaterialShape->ids);
    Heap_Free(mapPropMaterialShape->idsLocators);
    Heap_Free(mapPropMaterialShape);
}

void MapProp_GetMaterialShapeIDsCount(const int modelID, const MapPropMaterialShape *mapPropMaterialShape, u16 *idsCount) {
    *idsCount = mapPropMaterialShape->idsLocators[modelID].idsCount;
}

void MapProp_GetMaterialShapeIDsLocator(const int modelID, const MapPropMaterialShape *mapPropMaterialShape, u16 *idsCount, u16 *idsIndex) {
    *idsCount = mapPropMaterialShape->idsLocators[modelID].idsCount;
    *idsIndex = mapPropMaterialShape->idsLocators[modelID].idsIndex;
}

MapPropMaterialShapeIDs const *MapPropMaterialShape_GetMaterialShapeIDsAt(const u16 index, const MapPropMaterialShape *mapPropMaterialShape) {
    return &mapPropMaterialShape->ids[index];
}
