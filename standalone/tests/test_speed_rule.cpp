// Unit tests for standalone/src/speed_rule.h (no game data, no GPU/SDL).
// SPDX-License-Identifier: GPL-3.0-or-later
#include "speed_rule.h"

#include <cstdio>

namespace
{
int g_failures = 0;

void Check(bool cond, const char* expr, int line)
{
  if (!cond)
  {
    std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
    ++g_failures;
  }
}

#define CHECK(expr) Check((expr), #expr, __LINE__)
}  // namespace

int main()
{
  using host::SpeedRule;
  constexpr double DT = 1.0 / 60.0;

  // Normal speed (wanted <= 4) passes straight through.
  {
    SpeedRule rule;
    SpeedRule::Input in;
    in.wanted = 4;
    in.late = 20.0;
    in.seconds = DT;
    CHECK(rule.Step(in) == 4);
    CHECK(rule.Allowed(SpeedRule::Field, 4) == 4);
  }

  // Sustained lateness lowers the Field cap down toward 4, and Battle stops at least = 5.
  {
    SpeedRule rule;
    SpeedRule::Input in;
    in.kind = SpeedRule::Field;
    in.wanted = 12;
    in.late = 30.0;
    in.seconds = DT;
    for (int i = 0; i < 60 * 15; ++i)
      rule.Step(in);
    CHECK(rule.Allowed(SpeedRule::Field, 12) == 4);

    SpeedRule battle;
    SpeedRule::Input bin;
    bin.kind = SpeedRule::Battle;
    bin.wanted = 12;
    bin.late = 30.0;
    bin.seconds = DT;
    for (int i = 0; i < 60 * 15; ++i)
      battle.Step(bin);
    CHECK(battle.Allowed(SpeedRule::Battle, 12) == 5);
  }

  // Caps are kept independently per kind (Field vs WorldMap).
  {
    SpeedRule rule;
    SpeedRule::Input in;
    in.kind = SpeedRule::Field;
    in.wanted = 8;
    in.late = 30.0;
    in.seconds = DT;
    for (int i = 0; i < 60 * 10; ++i)
      rule.Step(in);
    CHECK(rule.Allowed(SpeedRule::Field, 8) < 8);
    CHECK(rule.Allowed(SpeedRule::WorldMap, 8) == 8);
  }

  // Plenty of spare time allows a lowered cap to climb back up toward wanted.
  {
    SpeedRule rule;
    SpeedRule::Input in;
    in.kind = SpeedRule::Field;
    in.wanted = 8;
    in.late = 30.0;
    in.seconds = DT;
    for (int i = 0; i < 60 * 10; ++i)
      rule.Step(in);
    const int lowered = rule.Allowed(SpeedRule::Field, 8);
    CHECK(lowered < 8);

    in.late = 0.0;
    in.slept = 0.7;
    for (int i = 0; i < 60 * 15; ++i)
      rule.Step(in);
    CHECK(rule.Allowed(SpeedRule::Field, 8) > lowered);
  }

  // Changing wanted resets that kind's cap to the new wanted speed.
  {
    SpeedRule rule;
    SpeedRule::Input in;
    in.kind = SpeedRule::Field;
    in.wanted = 12;
    in.late = 30.0;
    in.seconds = DT;
    for (int i = 0; i < 60 * 10; ++i)
      rule.Step(in);
    CHECK(rule.Allowed(SpeedRule::Field, 12) < 12);

    in.wanted = 8;
    in.late = 0.0;
    rule.Step(in);
    CHECK(rule.Allowed(SpeedRule::Field, 8) == 8);
  }

  // Immediate give-way scales with lateness without changing cap during settle period.
  {
    SpeedRule rule;
    SpeedRule::Input in;
    in.kind = SpeedRule::Field;
    in.wanted = 8;
    in.late = 24.0;
    in.seconds = DT;
    in.settle = true;
    CHECK(rule.Step(in) == 4);
    CHECK(rule.Allowed(SpeedRule::Field, 8) == 8);
  }

  if (g_failures != 0)
  {
    std::fprintf(stderr, "%d test check(s) failed\n", g_failures);
    return 1;
  }
  return 0;
}
