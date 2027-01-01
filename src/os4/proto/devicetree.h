// SPDX-License-Identifier: MPL-2.0
#pragma once

// The shared queries use the calling resource's DeviceTreeBase. They run
// inside the OS4 module, where no client IDeviceTree interface is open.
#include <devicetree.h>

#define DT_OpenKey(name) L_OpenKey((name), DeviceTreeBase)
#define DT_GetChild(key, prev) L_GetChild((key), (prev), DeviceTreeBase)
#define DT_FindProperty(key, property) L_FindProperty((key), (property), DeviceTreeBase)
#define DT_GetPropLen(property) L_GetPropLen((property), DeviceTreeBase)
#define DT_GetPropValue(property) ((CONST_APTR)L_GetPropValue((property), DeviceTreeBase))
#define DT_GetParent(key) L_GetParent((key), DeviceTreeBase)
#define DT_FindKeyByPHandle(phandle) L_FindKeyByPHandle((phandle), DeviceTreeBase)
#define DT_IsCompatible(key, name) L_IsCompatible((key), (name), DeviceTreeBase)
#define DT_IsAvailable(key) L_IsAvailable((key), DeviceTreeBase)
#define DT_GetDMARange(key, index, range) L_GetDMARange((key), (index), (range), DeviceTreeBase)
#define DT_GetReference(key, property, cellsName, index, reference) L_GetReference((key), (property), (cellsName), (index), (reference), DeviceTreeBase)
