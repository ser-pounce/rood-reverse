#pragma once
#include "common.h"
#include "camera.h"

int getCameraRoll(void);
int syncCameraAnglesFromPosition(SphericalCamera*);
void setCameraRoll(int arg0);
void setFarClip(int farClip, int fogDepthOverridden);
void initialiseCameraFromSpherical(VECTOR*, VECTOR*, int, int);
void getCameraPosition(VECTOR* outPosition);
void setCameraPosition(VECTOR* inPosition);
void getCameraLookAt(VECTOR* outLookAt);
void setCameraLookAt(VECTOR* inLookAt);
void setNearClip(int arg0);
