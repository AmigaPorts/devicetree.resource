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

#define DT_FindKeyByCompatible(prev, name) (IDeviceTree->DT_FindKeyByCompatible((prev), (name)))
#define DT_FindKeyByPHandle(phandle) (IDeviceTree->DT_FindKeyByPHandle((phandle)))
#define DT_FindKeyByAlias(alias) (IDeviceTree->DT_FindKeyByAlias((alias)))
#define DT_IsCompatible(key, name) (IDeviceTree->DT_IsCompatible((key), (name)))
#define DT_IsAvailable(key) (IDeviceTree->DT_IsAvailable((key)))
#define DT_GetRegAddress(key, index, address, size) (IDeviceTree->DT_GetRegAddress((key), (index), (address), (size)))
#define DT_GetBusAddress(bus, addrHigh, addrLow, length, address) (IDeviceTree->DT_GetBusAddress((bus), (addrHigh), (addrLow), (length), (address)))
#define DT_GetDMARange(key, index, range) (IDeviceTree->DT_GetDMARange((key), (index), (range)))
#define DT_GetInterrupt(key, index, interrupt) (IDeviceTree->DT_GetInterrupt((key), (index), (interrupt)))
#define DT_GetPCIInterrupt(bridge, devfn, pin, interrupt) (IDeviceTree->DT_GetPCIInterrupt((bridge), (devfn), (pin), (interrupt)))
#define DT_GetReference(key, property, cellsName, index, reference) (IDeviceTree->DT_GetReference((key), (property), (cellsName), (index), (reference)))
#define DT_GetPropULONG(key, property, defaultValue) (IDeviceTree->DT_GetPropULONG((key), (property), (defaultValue)))
#define DT_FindDMARange(key, address, length, addressBits, range) (IDeviceTree->DT_FindDMARange((key), (address), (length), (addressBits), (range)))
#define DT_IsPinFree(controller, pin) (IDeviceTree->DT_IsPinFree((controller), (pin)))
