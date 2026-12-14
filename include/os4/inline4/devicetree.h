// SPDX-License-Identifier: MPL-2.0
#pragma once

#include <interfaces/devicetree.h>

#define DT_OpenKey(name) (IDeviceTree->DT_OpenKey((name)))
#define DT_CloseKey(key) (IDeviceTree->DT_CloseKey((key)))
#define DT_GetChild(key, prev) (IDeviceTree->DT_GetChild((key), (prev)))
#define DT_FindProperty(key, name) (IDeviceTree->DT_FindProperty((key), (name)))
#define DT_GetProperty(key, prev) (IDeviceTree->DT_GetProperty((key), (prev)))
#define DT_GetPropLen(prop) (IDeviceTree->DT_GetPropLen((prop)))
#define DT_GetPropName(prop) (IDeviceTree->DT_GetPropName((prop)))
#define DT_GetPropValue(prop) (IDeviceTree->DT_GetPropValue((prop)))
#define DT_GetParent(key) (IDeviceTree->DT_GetParent((key)))
#define DT_GetKeyName(key) (IDeviceTree->DT_GetKeyName((key)))
#define DT_FindPropertyRecursive(key, name) (IDeviceTree->DT_FindPropertyRecursive((key), (name)))
