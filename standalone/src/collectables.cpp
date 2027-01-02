#include "collectables.h"

#include <array>

namespace host
{
namespace
{
// Mirrors minimap.cpp's STORY / STORY_FLAGS (USA, Europe, Japan).
struct RegionAddress
{
  u32 usa;
  u32 europe;
  u32 japan;
  operator u32() const
  {
    const u8 code = DiscHeader()[3];
    if (code == 'P')
      return europe;
    if (code == 'J')
      return japan;
    return usa;
  }
};

const RegionAddress STORY_FLAGS_ADDR{0x80310B3C, 0x803141BC, 0x803105BC};

constexpr std::array<CollectableEntry, 24> MOONFISH{{
    {2800, "Pirate Isle"},
    {2801, "Pirate Isle"},
    {2802, "Sailors' Island"},
    {2803, "Sailors' Island"},
    {2804, "Maramba"},
    {2805, "Maramba"},
    {2806, "Temple of Pyrynn"},
    {2807, "Temple of Pyrynn"},
    {2808, "Horteka"},
    {2809, "Horteka"},
    {2810, "Moon Stone Mtn."},
    {2811, "Rixis"},
    {2812, "Nasrad"},
    {2813, "Daccat's Island"},
    {2816, "Esparanza"},
    {2817, "Esparanza"},
    {2818, "Yafutoma"},
    {2819, "Mount Kazai"},
    {2820, "Tenkou Island"},
    {2814, "Crescent Isle"},
    {2815, "Crescent Isle"},
    {2821, "Ruins of Ice"},
    {2822, "Dangral Island"},
    {2823, "Dangral Island"},
}};

constexpr std::array<CollectableEntry, 28> CHAMS{{
    {2576, "Pirate Isle"},
    {2561, "Shrine Island"},
    {2577, "Sailors' Island"},
    {2579, "Maramba"},
    {2564, "Temple of Pyrynn"},
    {2580, "Horteka"},
    {2572, "King's Hideout"},
    {2571, "Moon Stone Mtn."},
    {2565, "Moon Stone Mtn."},
    {2562, "Rixis"},
    {2566, "Rixis"},
    {2586, "Gordo's Bistro"},
    {2581, "Nasrad"},
    {2574, "Daccat's Island"},
    {2567, "Daccat's Island"},
    {2583, "Esparanza"},
    {2584, "Yafutoma"},
    {2568, "Mount Kazai"},
    {2585, "Tenkou Island"},
    {2590, "Crescent Isle"},
    {2582, "Crescent Isle"},
    {2569, "Ruins of Ice"},
    {2570, "Ruins of Ice"},
    {2588, "Ilchymis' Island"},
    {2575, "Hamachou Island"},
    {2573, "Shrine Island (Soltis)"},
    {2578, "Soltis"},
    {2587, "Delphinus"},
}};

constexpr std::array<CollectableEntry, 88> DISCOVERIES{{
    {2917, "Pirate's Grave"},
    {2925, "Guidestones"},
    {2920, "Sky Coral"},
    {2927, "Silver Moon Pit"},
    {2949, "Topple Rock"},
    {2934, "Wandering Lake"},
    {2936, "Oasis"},
    {2935, "Sandfalls"},
    {2956, "Temple of Pyrynn"},
    {2942, "Beak Rock"},
    {2948, "Sky Anemone"},
    {2913, "Ixa'taka"},
    {2905, "Garpa Fruits"},
    {2906, "The Great Bird"},
    {2916, "Golden Man"},
    {2911, "Gates of Rixis"},
    {2912, "Ixa'takan Palace"},
    {2910, "Ixa'ness Village"},
    {2908, "Mysterious Rings"},
    {2909, "Will o' Wisps"},
    {2922, "Roc's Nest"},
    {2907, "The Giant Throne"},
    {2915, "Lighthouse Ruins"},
    {2924, "Ancient Palace"},
    {2930, "Skull Rock"},
    {2923, "Stone City"},
    {2932, "Ship Graveyard"},
    {2929, "Philosophy Stone"},
    {2939, "Balloon Flower"},
    {2952, "The Lands of Ice"},
    {2914, "Icebird"},
    {2954, "The Frozen Giant"},
    {2921, "Aurora"},
    {2938, "Blimp Wreck"},
    {2928, "Giant Squid Nest"},
    {2944, "Black Moon Stone"},
    {2953, "Yafutoma"},
    {2960, "Uguisu's Nest"},
    {2961, "Guardian Walls"},
    {2901, "Wanderbirds"},
    {2945, "Dheerse"},
    {2919, "Grieving Prince"},
    {2937, "Spice Island"},
    {2946, "Mystic Orchard"},
    {2947, "Inverse Isle"},
    {2951, "World is Round"},
    {2940, "Ruins of Rolana"},
    {2962, "Southern Cross"},
    {2931, "Rainbow Island"},
    {2918, "Moon Stone Lake"},
    {2963, "Iron Star"},
    {2904, "Alupas"},
    {2903, "Observatory"},
    {2900, "Dancing Lights"},
    {2959, "The Mother Tree"},
    {2955, "The Ghost Ship"},
    {2941, "Flutterflies"},
    {2958, "Eclipse Point"},
    {2926, "Loopers' Nest"},
    {2957, "Flying Machine"},
    {2933, "Valuan Wreckage"},
    {2902, "Rabbats"},
    {2950, "Bottomless Pit"},
    {2943, "Ancient Fish"},
    {2964, "Star Sand"},
    {2965, "Maroon Isle"},
    {2966, "Comma Stone"},
    {2967, "Turtala Pole"},
    {2968, "Wings of Gold"},
    {2969, "Giant's Hammer"},
    {2970, "Tricyclone"},
    {2971, "Map of Ages"},
    {2972, "Balloon Seed"},
    {2973, "Ice Lens"},
    {2974, "Paper Airship"},
    {2975, "Mirage Island"},
    {2976, "Ryuguu Turtle"},
    {2977, "Sky Ladder"},
    {2978, "Ryuguu Island"},
    {2979, "Tomb of Ice"},
    {2980, "Stone Lovers"},
    {2981, "Deep Iron Star"},
    {2982, "Sky Train"},
    {2983, "Flying Flail"},
    {2984, "Rolling Stone"},
    {2985, "Deep Snow"},
    {2986, "Longline"},
    {2987, "Moon Hamachou"},
}};
}  // namespace

std::span<const CollectableEntry> MoonfishList()
{
  return MOONFISH;
}

std::span<const CollectableEntry> ChamList()
{
  return CHAMS;
}

std::span<const CollectableEntry> DiscoveryList()
{
  return DISCOVERIES;
}

bool CollectableFlagSet(u32 flag)
{
  const u32 addr = static_cast<u32>(STORY_FLAGS_ADDR) + 4u * (flag >> 5);
  return ((Read32(addr) >> (flag & 31u)) & 1u) != 0u;
}

CollectableSummary CollectableCount(std::span<const CollectableEntry> entries)
{
  CollectableSummary summary;
  summary.total = static_cast<int>(entries.size());
  for (const CollectableEntry& entry : entries)
  {
    if (CollectableFlagSet(entry.flag))
      ++summary.found;
  }
  return summary;
}
}  // namespace host
