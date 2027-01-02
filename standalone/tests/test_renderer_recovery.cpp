// Unit tests for standalone/src/renderer_recovery.h (no game data, no GPU/SDL).
// SPDX-License-Identifier: GPL-3.0-or-later
#include "renderer_recovery.h"

#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;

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

struct TempDir
{
  fs::path path;
  TempDir()
  {
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    path = fs::temp_directory_path() / ("skies_test_recovery_" + std::to_string(stamp));
    fs::create_directories(path);
  }
  ~TempDir()
  {
    std::error_code ec;
    fs::remove_all(path, ec);
  }
};

void WriteFile(const fs::path& p, const std::string& content)
{
  fs::create_directories(p.parent_path());
  std::ofstream out(p, std::ios::trunc);
  out << content;
}
}  // namespace

int main()
{
  using host::RendererRecovery;

  // Id / Bit helpers.
  CHECK(RendererRecovery::Id("Direct3D 12") == 1);
  CHECK(RendererRecovery::Id("Vulkan") == 2);
  CHECK(RendererRecovery::Id("Direct3D 11") == 3);
  CHECK(RendererRecovery::Id("OpenGL ES") == 4);
  CHECK(RendererRecovery::Id("Unknown") == 0);
  CHECK(RendererRecovery::Bit(0) == 0);
  CHECK(RendererRecovery::Bit(5) == 0);
  CHECK(RendererRecovery::Bit(2) == (1u << 2));

  // Empty user directory disables recovery persistence cleanly.
  {
    RendererRecovery rec;
    CHECK(rec.Begin({}, 0, RendererRecovery::Windows));
    CHECK(rec.Try("Direct3D 12"));
    CHECK(rec.Mark().empty());
    rec.Clear();
  }

  // Hang before any picture (up = 0): next launch skips the backend that hung.
  {
    TempDir tmp;
    RendererRecovery run1;
    CHECK(run1.Begin(tmp.path, 0, RendererRecovery::Windows));
    CHECK(run1.Try("Direct3D 12"));
    CHECK(!run1.Try("Direct3D 12"));
    CHECK(fs::exists(tmp.path / "Cache" / "renderer-start-pending"));

    RendererRecovery run2;
    CHECK(run2.Begin(tmp.path, 0, RendererRecovery::Windows));
    CHECK(!run2.Try("Direct3D 12"));
    CHECK(run2.Try("Vulkan"));
  }

  // Confirmed with pictures (up = 1) and no crash mark: closing counts as player exit, not failure.
  {
    TempDir tmp;
    RendererRecovery run1;
    CHECK(run1.Begin(tmp.path, 0, RendererRecovery::Windows));
    CHECK(run1.Try("Direct3D 12"));
    run1.Confirm("Direct3D 12", true);

    RendererRecovery run2;
    CHECK(run2.Begin(tmp.path, 0, RendererRecovery::Windows));
    CHECK(run2.Try("Direct3D 12"));
  }

  // Confirmed with pictures (up = 1) PLUS crash mark: crash removes mark and skips that backend.
  {
    TempDir tmp;
    RendererRecovery run1;
    CHECK(run1.Begin(tmp.path, 0, RendererRecovery::Windows));
    CHECK(run1.Try("Vulkan"));
    run1.Confirm("Vulkan", true);
    WriteFile(run1.Mark(), "crash");

    RendererRecovery run2;
    CHECK(run2.Begin(tmp.path, 0, RendererRecovery::Windows));
    CHECK(!fs::exists(tmp.path / "Cache" / "renderer-start-crashed"));
    CHECK(!run2.Try("Vulkan"));
    CHECK(run2.Try("Direct3D 11"));
  }

  // Changing preference starts a fresh sequence.
  {
    TempDir tmp;
    RendererRecovery run1;
    CHECK(run1.Begin(tmp.path, 1, RendererRecovery::Windows));
    CHECK(run1.Try("Direct3D 12"));

    RendererRecovery run2;
    CHECK(run2.Begin(tmp.path, 2, RendererRecovery::Windows));
    CHECK(run2.Try("Direct3D 12"));
  }

  // Exhausting all supported backends returns false from Begin on next start.
  {
    TempDir tmp;
    RendererRecovery run1;
    CHECK(run1.Begin(tmp.path, 0, RendererRecovery::Linux));
    CHECK(run1.Try("Vulkan"));
    CHECK(run1.Try("OpenGL ES"));

    RendererRecovery run2;
    CHECK(!run2.Begin(tmp.path, 0, RendererRecovery::Linux));
  }

  // Corrupted / partial record is ignored safely.
  {
    TempDir tmp;
    WriteFile(tmp.path / "Cache" / "renderer-start-pending", "v3 0 2 1 0\n");
    RendererRecovery rec;
    CHECK(rec.Begin(tmp.path, 0, RendererRecovery::Windows));
    CHECK(rec.Try("Direct3D 12"));
  }

  // Legacy single-line backend record is respected and skipped on matching preference.
  {
    TempDir tmp;
    WriteFile(tmp.path / "Cache" / "renderer-start-pending", "Direct3D 12\n");
    RendererRecovery rec;
    CHECK(rec.Begin(tmp.path, 0, RendererRecovery::Windows));
    CHECK(!rec.Try("Direct3D 12"));
    CHECK(rec.Try("Vulkan"));
  }

  // Clear() deletes the pending marker.
  {
    TempDir tmp;
    RendererRecovery rec;
    CHECK(rec.Begin(tmp.path, 0, RendererRecovery::Windows));
    CHECK(rec.Try("Direct3D 12"));
    rec.Clear();
    CHECK(!fs::exists(tmp.path / "Cache" / "renderer-start-pending"));
  }

  if (g_failures != 0)
  {
    std::fprintf(stderr, "%d test check(s) failed\n", g_failures);
    return 1;
  }
  return 0;
}
