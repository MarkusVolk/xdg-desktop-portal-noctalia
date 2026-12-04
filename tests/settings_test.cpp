#include "settings/settings.h"

#include <cstdio>
#include <print>
#include <string>
#include <vector>

namespace {

  int failures = 0;

  void check(bool condition, const char* what) {
    if (!condition) {
      std::println(stderr, "FAIL: {}", what);
      ++failures;
    }
  }

} // namespace

int main() {
  using xdpn::settings::accentRgb;
  using xdpn::settings::namespaceMatches;

  const std::vector<std::string> none;
  check(namespaceMatches("org.gnome.desktop.interface", none), "empty list matches all");
  const std::vector<std::string> empty{""};
  check(namespaceMatches("org.freedesktop.appearance", empty), "empty pattern matches all");
  const std::vector<std::string> exact{"org.freedesktop.appearance"};
  check(namespaceMatches("org.freedesktop.appearance", exact), "exact match");
  check(!namespaceMatches("org.freedesktop.appearance.extra", exact), "no prefix without star");
  const std::vector<std::string> prefix{"org.gnome.*"};
  check(namespaceMatches("org.gnome.desktop.interface", prefix), "prefix match");
  check(!namespaceMatches("org.freedesktop.appearance", prefix), "prefix mismatch");

  const auto blue = accentRgb("blue");
  check(blue.has_value() && (*blue)[2] > 0.89 && (*blue)[2] < 0.9, "blue accent");
  check(!accentRgb("magenta").has_value(), "unknown accent");

  using xdpn::settings::themeAccent;
  const auto yellow = themeAccent("# comment\n[colors]\n  primary = \"#f7e9a8\"\non_primary = \"#302c1e\"\n");
  check(yellow.has_value() && (*yellow)[0] > 0.96 && (*yellow)[2] < 0.66 && (*yellow)[2] > 0.65, "theme primary");
  check(themeAccent("[colors]\nprimary_container = \"#585552\"\nprimary = \"#FF000080\"\n").has_value(),
        "primary after primary_container, with alpha");
  check(!themeAccent("[other]\nprimary = \"#f7e9a8\"\n").has_value(), "primary outside [colors]");
  check(!themeAccent("[colors]\nprimary = \"#f7e9\"\n").has_value(), "short hex");
  check(!themeAccent("").has_value(), "empty file");

  return failures == 0 ? 0 : 1;
}
