// SPDX-License-Identifier: MPL-2.0
#include "tree.h"

static uint32_t word(const uint8_t* p)
{
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}

static bool terminated(const uint8_t* p, uint32_t size)
{
    while (size--) {
        if (!*p++) {
            return true;
        }
    }

    return false;
}

// The original 68k resource prepends children and properties. Keep that
// iteration order, with all names and values pointing into the data Resident.
uint32_t indexTree(const uint8_t* blob, uint32_t available, of_node_t* storage, uint32_t capacity)
{
    if (!blob || available < sizeof(struct fdt_header) || word(blob) != FDT_MAGIC) {
        return 0;
    }

    uint32_t total = word(blob + 4);
    uint32_t offset = word(blob + 8);
    uint32_t strings = word(blob + 12);
    uint32_t names = word(blob + 32);
    uint32_t size = word(blob + 36);

    if (total > available || word(blob + 20) < 17 || word(blob + 24) > 17 ||
        offset < sizeof(struct fdt_header) || (offset & 3) || (size & 3) ||
        strings > total || names > total - strings || offset > strings || size > strings - offset) {
        return 0;
    }

    uint32_t end = offset + size;
    uint32_t depth = 0;
    uint32_t used = 0;
    of_node_t* parent = NULL;

    while (offset < end) {
        uint32_t token = word(blob + offset);
        offset += 4;

        if (token == FDT_NOP) {
            continue;
        }

        if (token == FDT_END) {
            return depth == 0 ? used : 0;
        }

        if (token == FDT_END_NODE) {
            if (!depth) {
                return 0;
            }

            --depth;
            if (storage) {
                parent = parent->on_parent;
            }
            continue;
        }

        if (token == FDT_BEGIN_NODE) {
            uint32_t start = offset;
            while (offset < end && blob[offset]) {
                ++offset;
            }

            if (offset == end || (!depth && (used || offset != start)) ||
                (depth && start == offset) || used > UINT32_MAX - sizeof(of_node_t)) {
                return 0;
            }

            if (storage) {
                if (sizeof(of_node_t) > capacity - used) {
                    return 0;
                }

                of_node_t* node = (of_node_t*)((uint8_t*)storage + used);
                node->on_parent = parent;
                node->on_name = (const char*)blob + start;
                node->on_children = NULL;
                node->on_properties = NULL;
                node->on_next = parent ? parent->on_children : NULL;
                if (parent) {
                    parent->on_children = node;
                }
                parent = node;
            }

            ++depth;
            used += sizeof(of_node_t);
            offset = (offset + 4) & ~3U;
            continue;
        }

        if (token != FDT_PROP || !depth || end - offset < 8 || used > UINT32_MAX - sizeof(of_property_t)) {
            return 0;
        }

        uint32_t length = word(blob + offset);
        uint32_t name = word(blob + offset + 4);
        offset += 8;
        if (length > end - offset || name >= names || !terminated(blob + strings + name, names - name)) {
            return 0;
        }

        if (storage) {
            if (sizeof(of_property_t) > capacity - used) {
                return 0;
            }

            of_property_t* property = (of_property_t*)((uint8_t*)storage + used);
            property->op_name = (const char*)blob + strings + name;
            property->op_value = length ? blob + offset : NULL;
            property->op_length = length;
            property->op_next = parent->on_properties;
            parent->on_properties = property;
        }

        used += sizeof(of_property_t);
        offset += (length + 3) & ~3U;
    }

    return 0;
}
