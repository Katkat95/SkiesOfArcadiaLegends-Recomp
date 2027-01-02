#pragma once

#include <span>

#include "host.h"

namespace host
{
struct CollectableEntry
{
  u32 flag;
  const char* location;
};

struct CollectableSummary
{
  int found = 0;
  int total = 0;
};

std::span<const CollectableEntry> MoonfishList();
std::span<const CollectableEntry> ChamList();
std::span<const CollectableEntry> DiscoveryList();

bool CollectableFlagSet(u32 flag);
CollectableSummary CollectableCount(std::span<const CollectableEntry> entries);
}  // namespace host
