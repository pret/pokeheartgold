#ifndef POKEHEARTGOLD_CAMERA_TRANSLATION_H
#define POKEHEARTGOLD_CAMERA_TRANSLATION_H

#include "camera.h"
#include "sys_task_api.h"

typedef struct CameraTranslationPathTemplate_Sub {
    u16 angleX;
    u16 perspectiveAngle;
    VecFx32 position;
} CameraTranslationPathTemplate_Sub;

typedef struct CameraTranslationPathTemplate {
    CameraTranslationPathTemplate_Sub sub;
    fx32 distance;
} CameraTranslationPathTemplate;

typedef struct GFCameraTranslationWrapper {
    Camera *camera;
    u8 duration;
    u8 step;
    u8 mode;
    u8 active;
    struct CameraTranslationPathTemplate init;
    struct CameraTranslationPathTemplate target;
    SysTask *task; // returned from SysTask_CreateOnMainQueue
} GFCameraTranslationWrapper;

GFCameraTranslationWrapper *CreateCameraTranslationWrapper(enum HeapID heapID, Camera *camera);
void DeleteCameraTranslationWrapper(GFCameraTranslationWrapper *wrapper);
void SetCameraTranslationPath(GFCameraTranslationWrapper *wrapper, struct CameraTranslationPathTemplate *template, int duration);
u8 IsCameraTranslationFinished(GFCameraTranslationWrapper *wrapper);

#endif // POKEHEARTGOLD_CAMERA_TRANSLATION_H
