// SPDX-License-Identifier: MPL-2.0
#pragma once

#include <exec/interfaces.h>

// Native main interface, version 1. Keep the order of sfd/devicetree_lib.sfd.
struct DeviceTreeIFace {
    struct InterfaceData Data;

    ULONG APICALL (*Obtain)(struct DeviceTreeIFace* Self);
    ULONG APICALL (*Release)(struct DeviceTreeIFace* Self);
    APTR APICALL (*Expunge)(struct DeviceTreeIFace* Self);
    struct Interface* APICALL (*Clone)(struct DeviceTreeIFace* Self);

    APTR APICALL (*DT_OpenKey)(struct DeviceTreeIFace* Self, CONST_STRPTR name);
    void APICALL (*DT_CloseKey)(struct DeviceTreeIFace* Self, APTR key);
    APTR APICALL (*DT_GetChild)(struct DeviceTreeIFace* Self, APTR key, APTR prev);
    APTR APICALL (*DT_FindProperty)(struct DeviceTreeIFace* Self, APTR key, CONST_STRPTR property);
    APTR APICALL (*DT_GetProperty)(struct DeviceTreeIFace* Self, APTR key, APTR prev);
    ULONG APICALL (*DT_GetPropLen)(struct DeviceTreeIFace* Self, APTR property);
    CONST_STRPTR APICALL (*DT_GetPropName)(struct DeviceTreeIFace* Self, APTR property);
    CONST_APTR APICALL (*DT_GetPropValue)(struct DeviceTreeIFace* Self, APTR property);
    APTR APICALL (*DT_GetParent)(struct DeviceTreeIFace* Self, APTR key);
    CONST_STRPTR APICALL (*DT_GetKeyName)(struct DeviceTreeIFace* Self, APTR key);
    APTR APICALL (*DT_FindPropertyRecursive)(struct DeviceTreeIFace* Self, APTR key, CONST_STRPTR property);
};
