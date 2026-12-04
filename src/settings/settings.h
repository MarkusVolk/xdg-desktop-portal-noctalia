#pragma once

#include "dbus/interface.h"

#include <gio/gio.h>

#include <array>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace xdpn {

  // org.freedesktop.impl.portal.Settings: the desktop GSettings schemas, plus the
  // org.freedesktop.appearance keys derived from them. accent-color is the Noctalia theme's primary
  // color while the template's colors.toml provides one, else GNOME's accent-color.
  class Settings {
  public:
    explicit Settings(GDBusConnection* connection);
    ~Settings();

    Settings(const Settings&) = delete;
    Settings& operator=(const Settings&) = delete;
    Settings(Settings&&) = delete;
    Settings& operator=(Settings&&) = delete;

  private:
    struct Schema {
      std::string name;
      GSettingsSchema* schema = nullptr;
      GSettings* settings = nullptr;
      gulong changedHandler = 0;
    };

    void handle(const std::string& method, GVariant* parameters, GDBusMethodInvocation* invocation);
    void onChanged(const Schema& schema, const char* key);
    [[nodiscard]] const Schema* find(std::string_view name) const;
    [[nodiscard]] GVariant* appearance(std::string_view key) const;
    void reloadThemeAccent();

    std::vector<std::unique_ptr<Schema>> m_schemas;
    std::unique_ptr<dbus::Interface> m_interface;
    GFileMonitor* m_paletteMonitor = nullptr;
    std::optional<std::array<double, 3>> m_themeAccent;
  };

  namespace settings {

    // An empty pattern list or an empty pattern matches all; a trailing '*' matches a prefix.
    [[nodiscard]] bool namespaceMatches(std::string_view name, std::span<const std::string> patterns);

    // org.gnome.desktop.interface accent-color names to sRGB, the libadwaita palette.
    [[nodiscard]] std::optional<std::array<double, 3>> accentRgb(std::string_view name);

    // `primary` of the `[colors]` table in the colors.toml a Noctalia template renders, "#rrggbb" or
    // "#rrggbbaa", as sRGB.
    [[nodiscard]] std::optional<std::array<double, 3>> themeAccent(std::string_view text);

    // $XDG_CONFIG_HOME/xdg-desktop-portal-noctalia/colors.toml.
    [[nodiscard]] std::string palettePath();

  } // namespace settings

} // namespace xdpn
