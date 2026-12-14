// SPDX-License-Identifier: MPL-2.0
#include "tree.h"

#ifndef __amigaos4__
#error Build with the AmigaOS 4 SDK
#endif

#define CHECK(test) do { if (!(test)) { return __LINE__; } } while (0)

struct TestTree {
    struct fdt_header header;
    struct fdt_reserve_entry terminator;
    uint32_t tokens[19];
    char names[12];
};

int main(void)
{
    struct TestTree tree = {
        .header = {
            .magic = FDT_MAGIC,
            .totalsize = sizeof(tree),
            .off_dt_struct = __builtin_offsetof(struct TestTree, tokens),
            .off_dt_strings = __builtin_offsetof(struct TestTree, names),
            .off_mem_rsvmap = __builtin_offsetof(struct TestTree, terminator),
            .version = 17,
            .last_comp_version = 16,
            .size_dt_strings = sizeof(tree.names),
            .size_dt_struct = sizeof(tree.tokens)
        },
        .tokens = {
            FDT_BEGIN_NODE, 0,
            FDT_PROP, 3, 0, 0x61620000,
            FDT_NOP,
            FDT_BEGIN_NODE, 0x61403000,
            FDT_PROP, 0, 6,
            FDT_END_NODE,
            FDT_BEGIN_NODE, 0x62403000,
            FDT_END_NODE, FDT_END_NODE, FDT_NOP, FDT_END
        },
        .names = "model\0empty"
    };

    const uint8_t* blob = (const uint8_t*)&tree;
    union {
        of_node_t root;
        uint8_t data[3 * sizeof(of_node_t) + 2 * sizeof(of_property_t)];
    } index;

    uint32_t bytes = indexTree(blob, sizeof(tree), NULL, 0);
    CHECK(bytes == sizeof(index.data));
    CHECK(!indexTree(blob, sizeof(tree), &index.root, bytes - 1));
    CHECK(indexTree(blob, sizeof(tree), &index.root, bytes) == bytes);

    struct DeviceTreeBase resource = { .dt_Root = &index.root, .dt_StrNull = "(null)" };
    of_node_t* root = L_OpenKey("/", &resource);
    of_node_t* a = L_OpenKey("/a", &resource);
    of_node_t* b = L_OpenKey("/b@0", &resource);
    CHECK(root == &index.root && a && b);
    CHECK(L_GetChild(root, NULL, &resource) == b);
    CHECK(L_GetChild(root, b, &resource) == a);
    CHECK(L_GetParent(b, &resource) == root);
    CHECK(!_strcmp(L_GetKeyName(a, &resource), "a@0"));
    CHECK(!_strcmp(L_GetKeyName(NULL, &resource), "(null)"));

    of_property_t* empty = L_GetProperty(a, NULL, &resource);
    CHECK(empty && !L_GetPropLen(empty, &resource) && !L_GetPropValue(empty, &resource));
    CHECK(!_strcmp(L_GetPropName(empty, &resource), "empty"));
    of_property_t* model = L_FindPropertyRecursive(a, "model", &resource);
    CHECK(model && model == L_FindProperty(root, "model", &resource));
    CHECK(L_GetPropLen(model, &resource) == 3 && !_strcmp(L_GetPropValue(model, &resource), "ab"));
    L_CloseKey(root, &resource);

    for (uint32_t size = 0; size < sizeof(tree); ++size) {
        CHECK(!indexTree(blob, size, NULL, 0));
    }

    tree.tokens[3] = UINT32_MAX;
    CHECK(!indexTree(blob, sizeof(tree), NULL, 0));
    tree.tokens[3] = 3;
    tree.tokens[11] = sizeof(tree.names);
    CHECK(!indexTree(blob, sizeof(tree), NULL, 0));
    tree.tokens[11] = 6;
    tree.names[11] = 'x';
    CHECK(!indexTree(blob, sizeof(tree), NULL, 0));
    tree.names[11] = 0;
    tree.tokens[16] = FDT_NOP;
    CHECK(!indexTree(blob, sizeof(tree), NULL, 0));
    tree.tokens[16] = FDT_END_NODE;
    tree.tokens[17] = FDT_END_NODE;
    CHECK(!indexTree(blob, sizeof(tree), NULL, 0));
    tree.tokens[17] = FDT_NOP;
    tree.header.off_dt_strings = UINT32_MAX;
    CHECK(!indexTree(blob, sizeof(tree), NULL, 0));
    return 0;
}
