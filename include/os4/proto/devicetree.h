// SPDX-License-Identifier: MPL-2.0
#pragma once

#include <interfaces/devicetree.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __NOLIBBASE__
extern struct Library* DeviceTreeBase;
#endif

#ifndef __NOGLOBALIFACE__
extern struct DeviceTreeIFace* IDeviceTree;
#endif

#ifdef __cplusplus
}
#endif

#ifdef __USE_INLINE__
#include <inline4/devicetree.h>
#endif
