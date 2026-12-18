#ifndef POKEHEARTGOLD_FIELD_MAP_PROP_MATERIAL_SHAPE_H
#define POKEHEARTGOLD_FIELD_MAP_PROP_MATERIAL_SHAPE_H

#include "global.h"

typedef struct MapPropMaterialShapeIDsLocator {
    u16 idsCount;
    u16 idsIndex;
} MapPropMaterialShapeIDsLocator;

typedef struct MapPropMaterialShapeIDs {
    u16 materialID;
    u16 shapeID;
} MapPropMaterialShapeIDs;

typedef struct MapPropMaterialShape {
    MapPropMaterialShapeIDsLocator *idsLocators;
    MapPropMaterialShapeIDs *ids;
} MapPropMaterialShape;

MapPropMaterialShape *MapPropMaterialShape_Alloc(void);
void MapPropMaterialShape_Load(const char *path, MapPropMaterialShape *mapPropMaterialShape);
void MapPropMaterialShape_Free(MapPropMaterialShape *mapPropMaterialShape);
void MapProp_GetMaterialShapeIDsCount(const int modelID, const MapPropMaterialShape *mapPropMaterialShape, u16 *idsCount);
void MapProp_GetMaterialShapeIDsLocator(const int modelID, const MapPropMaterialShape *mapPropMaterialShape, u16 *idsCount, u16 *idsIndex);
MapPropMaterialShapeIDs const *MapPropMaterialShape_GetMaterialShapeIDsAt(const u16 index, const MapPropMaterialShape *mapPropMaterialShape);

#endif // POKEHEARTGOLD_FIELD_MAP_PROP_MATERIAL_SHAPE_H
