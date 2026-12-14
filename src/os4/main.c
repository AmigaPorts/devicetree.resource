// SPDX-License-Identifier: MPL-2.0
#include "tree.h"
#include <exec/exec.h>
#include <dos/dos.h>
#include <interfaces/devicetree.h>
#include <interfaces/exec.h>

const char deviceName[] = "devicetree.resource";
const char deviceIdString[] = VERSION_STRING;

static ULONG obtain(struct Interface* self)
{
    return self->Data.RefCount++;
}

static ULONG release(struct Interface* self)
{
    return self->Data.RefCount--;
}

static struct DeviceTreeBase* base(struct DeviceTreeIFace* self)
{
    return (struct DeviceTreeBase*)self->Data.LibBase;
}

static APTR openKey(struct DeviceTreeIFace* self, CONST_STRPTR name)
{
    return L_OpenKey(name, base(self));
}

static void closeKey(struct DeviceTreeIFace* self, APTR key)
{
    L_CloseKey(key, base(self));
}

static APTR getChild(struct DeviceTreeIFace* self, APTR key, APTR prev)
{
    return L_GetChild(key, prev, base(self));
}

static APTR findProperty(struct DeviceTreeIFace* self, APTR key, CONST_STRPTR name)
{
    return L_FindProperty(key, name, base(self));
}

static APTR getProperty(struct DeviceTreeIFace* self, APTR key, APTR prev)
{
    return L_GetProperty(key, prev, base(self));
}

static ULONG getPropLen(struct DeviceTreeIFace* self, APTR property)
{
    return L_GetPropLen(property, base(self));
}

static CONST_STRPTR getPropName(struct DeviceTreeIFace* self, APTR property)
{
    return L_GetPropName(property, base(self));
}

static CONST_APTR getPropValue(struct DeviceTreeIFace* self, APTR property)
{
    return L_GetPropValue(property, base(self));
}

static APTR getParent(struct DeviceTreeIFace* self, APTR key)
{
    return L_GetParent(key, base(self));
}

static CONST_STRPTR getKeyName(struct DeviceTreeIFace* self, APTR key)
{
    return L_GetKeyName(key, base(self));
}

static APTR findPropertyRecursive(struct DeviceTreeIFace* self, APTR key, CONST_STRPTR name)
{
    return L_FindPropertyRecursive(key, name, base(self));
}

static const APTR methods[] = {
    obtain, release, NULL, NULL,
    openKey, closeKey, getChild, findProperty, getProperty, getPropLen,
    getPropName, getPropValue, getParent, getKeyName, findPropertyRecursive,
    (APTR)-1
};

static const struct TagItem mainTags[] = {
    { MIT_Name, (ULONG)"main" },
    { MIT_VectorTable, (ULONG)methods },
    { MIT_Version, 1 },
    { TAG_DONE, 0 }
};

static const struct TagItem* const interfaces[] = { mainTags, NULL };

static const struct TagItem libraryTags[] = {
    { CLT_DataSize, sizeof(struct DeviceTreeBase) },
    { CLT_Interfaces, (ULONG)interfaces },
    { CLT_NoLegacyIFace, TRUE },
    { TAG_DONE, 0 }
};

static APTR init(APTR unused, BPTR seglist, struct ExecBase* sys)
{
    (void)unused;
    (void)seglist;
    struct ExecIFace* exec = (struct ExecIFace*)sys->MainInterface;
    APTR existing = exec->OpenResource(deviceName);
    if (existing) {
        return existing;
    }

    const struct Resident* data = exec->FindResident("emu68.dtb");
    if (!data || data->rt_MatchWord != RTC_MATCHWORD || data->rt_MatchTag != data ||
        data->rt_Flags || (uintptr_t)data->rt_Init < (uintptr_t)(data + 1) ||
        (uintptr_t)data->rt_Init >= (uintptr_t)data->rt_EndSkip) {
        return NULL;
    }

    uint32_t available = (uintptr_t)data->rt_EndSkip - (uintptr_t)data->rt_Init;
    uint32_t bytes = indexTree(data->rt_Init, available, NULL, 0);
    if (!bytes) {
        return NULL;
    }

    const struct TagItem tags[] = { { AVT_Type, MEMF_SHARED }, { TAG_DONE, 0 } };
    of_node_t* root = exec->AllocVecTagList(bytes, tags);
    if (!root || indexTree(data->rt_Init, available, root, bytes) != bytes) {
        if (root) {
            exec->FreeVec(root);
        }
        return NULL;
    }

    struct DeviceTreeBase* resource = (struct DeviceTreeBase*)exec->CreateLibrary(libraryTags);
    if (!resource) {
        exec->FreeVec(root);
        return NULL;
    }

    struct Library* lib = &resource->dt_Node;
    lib->lib_Node.ln_Name = (STRPTR)deviceName;
    lib->lib_Node.ln_Type = NT_RESOURCE;
    lib->lib_Node.ln_Pri = 120;
    lib->lib_Version = DT_VERSION;
    lib->lib_Revision = DT_REVISION;
    lib->lib_IdString = (STRPTR)deviceIdString;
    resource->dt_ExecBase = sys;
    resource->dt_Root = root;
    resource->dt_StrNull = "(null)";

    exec->AddResource(resource);
    return resource;
}

const struct Resident RomTag __attribute__((used)) = {
    RTC_MATCHWORD, (struct Resident*)&RomTag, (APTR)(&RomTag + 1),
    RTF_NATIVE | RTF_COLDSTART, DT_VERSION, NT_RESOURCE, DT_PRIORITY,
    (STRPTR)deviceName, (STRPTR)deviceIdString, (APTR)init
};
