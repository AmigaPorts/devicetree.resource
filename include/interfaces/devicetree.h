// SPDX-License-Identifier: MPL-2.0
#pragma once

#include <exec/interfaces.h>
#include <resources/devicetree.h>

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

    // Appended in devicetree.resource 2.0.
    APTR APICALL (*DT_FindKeyByCompatible)(struct DeviceTreeIFace* Self, APTR prev, CONST_STRPTR name);
    APTR APICALL (*DT_FindKeyByPHandle)(struct DeviceTreeIFace* Self, ULONG phandle);
    APTR APICALL (*DT_FindKeyByAlias)(struct DeviceTreeIFace* Self, CONST_STRPTR alias);
    LONG APICALL (*DT_IsCompatible)(struct DeviceTreeIFace* Self, APTR key, CONST_STRPTR name);
    LONG APICALL (*DT_IsAvailable)(struct DeviceTreeIFace* Self, APTR key);
    LONG APICALL (*DT_GetRegAddress)(struct DeviceTreeIFace* Self, APTR key, ULONG index, APTR* address, ULONG* size);
    LONG APICALL (*DT_GetBusAddress)(struct DeviceTreeIFace* Self, APTR bus, ULONG addrHigh, ULONG addrLow, ULONG length, APTR* address);
    LONG APICALL (*DT_GetDMARange)(struct DeviceTreeIFace* Self, APTR key, ULONG index, struct DTDMARange* range);
    LONG APICALL (*DT_GetInterrupt)(struct DeviceTreeIFace* Self, APTR key, ULONG index, struct DTInterrupt* interrupt);
    LONG APICALL (*DT_GetPCIInterrupt)(struct DeviceTreeIFace* Self, APTR bridge, ULONG devfn, ULONG pin, struct DTInterrupt* interrupt);
    LONG APICALL (*DT_GetReference)(struct DeviceTreeIFace* Self, APTR key, CONST_STRPTR property, CONST_STRPTR cellsName, ULONG index, struct DTReference* reference);
    ULONG APICALL (*DT_GetPropULONG)(struct DeviceTreeIFace* Self, APTR key, CONST_STRPTR property, ULONG defaultValue);
    LONG APICALL (*DT_FindDMARange)(struct DeviceTreeIFace* Self, APTR key, APTR address, ULONG length, ULONG addressBits, struct DTDMARange* range);
    LONG APICALL (*DT_IsPinFree)(struct DeviceTreeIFace* Self, APTR controller, ULONG pin);
};
