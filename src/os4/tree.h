// SPDX-License-Identifier: MPL-2.0
#pragma once

#include "devicetree.h"
#include <stdbool.h>

// With no storage, validate the entire FDT and return the index size in bytes.
uint32_t indexTree(const uint8_t* blob, uint32_t available, of_node_t* storage, uint32_t capacity);
