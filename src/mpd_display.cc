// ISC License
//
// Copyright (c) 2026 Stephen Seo
//
// Permission to use, copy, modify, and/or distribute this software for any
// purpose with or without fee is hereby granted, provided that the above
// copyright notice and this permission notice appear in all copies.
//
// THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH
// REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY
// AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT,
// INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM
// LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR
// OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR
// PERFORMANCE OF THIS SOFTWARE.

#include "mpd_display.h"

// local includes
#include "args.h"
#include "constants.h"
#include "helpers.h"
#include "mpd_client.h"

// standard library includes
#include <chrono>
#include <cmath>
#include <format>
#include <vector>

// third-party includes
#include <raylib.h>

FontWrapper::FontWrapper(std::string filename, std::string text)
    : font(), flags() {
  int codepoints_count = 0;
  int *codepoints = LoadCodepoints(text.c_str(), &codepoints_count);

  std::unordered_set<int> unique_codepoints;
  std::vector<int> codepoints_v;

  for (int idx = 0; idx < codepoints_count; ++idx) {
    if (auto iter = unique_codepoints.find(codepoints[idx]);
        iter == unique_codepoints.end()) {
      codepoints_v.push_back(codepoints[idx]);
      unique_codepoints.insert(codepoints[idx]);
    }
  }

  Font f = LoadFontEx(filename.c_str(), TEXT_LOAD_SIZE, codepoints_v.data(),
                      static_cast<int>(codepoints_v.size()));
  UnloadCodepoints(codepoints);
  if (f.baseSize != 0 && f.texture.id != GetFontDefault().texture.id) {
    SetTextureFilter(f.texture, TEXTURE_FILTER_BILINEAR);
    font = std::make_unique<Font>(f);
  }
}

FontWrapper::FontWrapper()
    : font(std::make_unique<Font>(GetFontDefault())), flags() {
  flags.set(0);
}

FontWrapper::~FontWrapper() {
  if (!flags.test(0) && font) {
    UnloadFont(*font);
  }
}

FontWrapper::FontWrapper(FontWrapper &&other)
    : font(std::move(other.font)), flags(std::move(other.flags)) {
  other.font = std::make_unique<Font>(GetFontDefault());
  other.flags.set(0);
}

FontWrapper &FontWrapper::operator=(FontWrapper &&other) {
  if (!flags.test(0) && font) {
    UnloadFont(*font);
  }

  font = std::move(other.font);
  flags = std::move(other.flags);

  other.font = std::make_unique<Font>(GetFontDefault());
  other.flags.set(0);

  return *this;
}

const Font *FontWrapper::get() const {
  if (font) {
    return font.get();
  } else {
    return nullptr;
  }
}

bool FontWrapper::is_default() const { return flags.test(0); }

MPDDisplay::MPDDisplay(const std::bitset<64> &args_flags, LogLevel level)
    : level(level),
      flags(),
      texture(),
      refresh_timepoint(std::chrono::steady_clock::now()),
      remaining_x(0),
      remaining_y(0),
      title_x(0),
      title_y(0),
      artist_x(0),
      artist_y(0),
      album_x(0),
      album_y(0),
      filename_x(0),
      filename_y(0),
      img_load_fail_count(0) {
  flags.set(1);
  flags.set(16);
}

MPDDisplay::~MPDDisplay() {
  if (texture) {
    UnloadTexture(*texture);
  }

  if (default_font) {
    UnloadFont(*default_font);
  }
}

MPDDisplay::MPDDisplay(MPDDisplay &&other)
    : level(other.level),
      flags(std::move(other.flags)),
      texture(std::move(other.texture)),
      refresh_timepoint(std::move(other.refresh_timepoint)),
      remaining_x(0),
      remaining_y(0),
      title_x(0),
      title_y(0),
      artist_x(0),
      artist_y(0),
      album_x(0),
      album_y(0),
      filename_x(0),
      filename_y(0) {}

MPDDisplay &MPDDisplay::operator=(MPDDisplay &&other) {
  level = other.level;
  flags = std::move(other.flags);
  texture = std::move(other.texture);
  refresh_timepoint = std::move(other.refresh_timepoint);

  return *this;
}

void MPDDisplay::update(MPDClient &cli, const Args &args) {
  if (!cli.is_ok()) {
    return;
  }

  const auto now_timepoint = std::chrono::steady_clock::now();

  if (!raylib_default_font) {
    raylib_default_font = std::make_shared<Font>(GetFontDefault());
  }

  if (!flags.test(6) && !default_font &&
      !args.get_default_font_filename().empty()) {
    flags.set(6);
    Font f = LoadFontEx(args.get_default_font_filename().c_str(),
                        static_cast<int>(scaled_font_size(args)), nullptr, 0);
    if (f.baseSize != 0) {
      default_font = std::make_shared<Font>(f);
    }
  }

  if (flags.test(3)) {
    // password prompt
    if (IsKeyPressed(KEY_BACKSPACE) && !cached_pass.empty()) {
      if (cached_pass.back() & 0x80) {
        while ((cached_pass.back() & 0xC0) == 0x80) {
          cached_pass.pop_back();
        }
      }
      cached_pass.pop_back();
    } else if (IsKeyPressed(KEY_ENTER)) {
      flags.set(4);
      flags.reset(3);
      return;
    }

    int ret = 1;
    while (ret != 0) {
      ret = GetCharPressed();
      if (ret != 0) {
        if (ret <= 0x7F) {
          cached_pass.push_back(static_cast<char>(ret));
        } else {
          const char *utf8_parts = reinterpret_cast<char *>(&ret);
          for (size_t idx = 0; idx < 4; ++idx) {
            if (utf8_parts[idx] != 0) {
              cached_pass.push_back(utf8_parts[idx]);
            } else {
              break;
            }
          }
        }
      }
    }

    if (args.get_flags().test(26)) {
      if (display_pass != "password: (echo disabled)") {
        display_pass = "password: (echo disabled)";
      }
    } else {
      display_pass = "password: ";
      for ([[maybe_unused]] char _unused : cached_pass) {
        display_pass.push_back('*');
      }
    }

    return;
  }

  // Check if song changed, invalidate caches if so.
  if (cached_filename.empty() || cached_filename != cli.get_song_filename()) {
    flags.set(1);
    cached_filename = cli.get_song_filename();

    flags.reset(7);
    flags.reset(8);
    flags.reset(9);
    flags.reset(10);

    flags.reset(11);
    flags.reset(12);
    flags.reset(13);
    flags.reset(14);

    flags.reset(17);
    img_load_fail_count = 0;

    flags.set(15);
  }

  if ((!texture || flags.test(1)) && !flags.test(17)) {
    // Load next album art image.
    const auto &cli_image = cli.get_album_art();
    if (cli_image.has_value()) {
      std::string ext;
      if (cli.get_album_art_mime_type() == "image/jpeg") {
        ext = ".jpg";
      } else if (cli.get_album_art_mime_type() == "image/png") {
        ext = ".png";
      } else if (cli.get_album_art_mime_type() == "image/gif") {
        ext = ".gif";
      }

      LOG_PRINT(level, LogLevel::DEBUG,
                "Attempting LoadImageFromMemory with size {}, ext {}",
                cli_image->size(), ext);
      Image art_img = LoadImageFromMemory(
          ext.c_str(),
          reinterpret_cast<const unsigned char *>(cli_image.value().data()),
          static_cast<int>(cli_image.value().size()));
      if (art_img.data != nullptr) {
        if (texture) {
          UnloadTexture(*texture);
          texture.reset();
        }

        texture = std::make_unique<Texture>(LoadTextureFromImage(art_img));
        if (texture->width != 0 && texture->height != 0) {
          flags.set(2);
          flags.reset(1);
          SetTextureFilter(*texture, TEXTURE_FILTER_BILINEAR);
          img_load_fail_count = 0;
        } else {
          texture.reset();
          if (img_load_fail_count > MAX_IMAGE_LOAD_FAILURE) {
            flags.set(17);
            LOG_PRINT(level, LogLevel::ERROR,
                      "ERROR: Failed to load album art!");
          } else {
            cli.request_refetch_album_art();
            ++img_load_fail_count;
          }
        }

        UnloadImage(art_img);
      } else {
        if (texture) {
          UnloadTexture(*texture);
          texture.reset();
        }
        if (img_load_fail_count > MAX_IMAGE_LOAD_FAILURE) {
          flags.set(17);
          LOG_PRINT(level, LogLevel::ERROR, "ERROR: Failed to load album art!");
        } else {
          cli.request_refetch_album_art();
          ++img_load_fail_count;
        }
      }
    }
  }

  if (flags.test(2) && !flags.test(1)) {
    // Calculate album art position.
    const int swidth = GetScreenWidth();
    const int sheight = GetScreenHeight();
    const float fswidth = static_cast<const float>(swidth);
    const float fsheight = static_cast<const float>(sheight);

    const float ftexture_w = static_cast<const float>(texture->width);
    const float ftexture_h = static_cast<const float>(texture->height);

    float xscale = fswidth / ftexture_w;
    float yscale = fsheight / ftexture_h;

    texture_scale = args.get_flags().test(7) ? 1.0F
                    : xscale > yscale        ? yscale
                                             : xscale;

    if (args.get_flags().test(16)) {
      texture_x = 0.0F;
    } else if (args.get_flags().test(17)) {
      texture_x = fswidth - ftexture_w * texture_scale;
    } else {
      texture_x = (fswidth - ftexture_w * texture_scale) / 2.0F;
    }

    if (args.get_flags().test(24)) {
      texture_y = 0;
    } else if (args.get_flags().test(25)) {
      texture_y = fsheight - ftexture_h * texture_scale;
    } else {
      texture_y = (fsheight - ftexture_h * texture_scale) / 2.0F;
    }

    flags.reset(2);
  }

  if (!args.get_flags().test(9)) {
    update_remaining_texts(cli, args);
    if (now_timepoint - refresh_timepoint > REFRESH_DURATION) {
      refresh_timepoint = now_timepoint;
      if (flags.test(0)) {
        flags.reset(7);
        flags.reset(8);
        flags.reset(9);
        flags.reset(10);
        flags.reset(0);

        flags.reset(11);
        flags.reset(12);
        flags.reset(13);
        flags.reset(14);

        flags.set(15);
      } else {
        update_draw_texts(cli, args);
      }
    }
  }

  if (args.get_flags().test(19) && IsKeyPressed(KEY_H)) {
    flags.flip(16);
  } else if (!args.get_flags().test(19)) {
    flags.set(16, !IsKeyDown(KEY_H));
  }
}

void MPDDisplay::draw(const MPDClient &cli, const Args &args) {
  if (flags.test(5)) {
    if (args.get_bg_grayscale() < 128) {
      DrawText("Failed authenticating to MPD!", 0, 0, 12, WHITE);
    } else {
      DrawText("Failed authenticating to MPD!", 0, 0, 12, BLACK);
    }
    return;
  } else if (flags.test(3)) {
    if (args.get_bg_grayscale() < 128) {
      DrawText(display_pass.c_str(), 0, 0, 12, WHITE);
    } else {
      DrawText(display_pass.c_str(), 0, 0, 12, BLACK);
    }
    return;
  }

  if (texture) {
    DrawTextureEx(*texture, {texture_x, texture_y}, 0.0F, texture_scale, WHITE);
  }

  if (!args.get_flags().test(9) && flags.test(16)) {
    draw_draw_texts(cli, args);
  }
}

void MPDDisplay::request_reposition_texture(const Args &args) {
  flags.set(2);

  flags.set(0);

#ifndef NDEBUG
  LOG_PRINT(level, LogLevel::DEBUG, "scaled_font_size: {}",
            scaled_font_size(args));
#endif
}

void MPDDisplay::request_password_prompt() {
  if (!flags.test(3)) {
    flags.set(3);
    flags.reset(4);
    cached_pass.clear();
  }
}

std::optional<std::string> MPDDisplay::fetch_prompted_pass() {
  if (flags.test(4) && !flags.test(3)) {
    return cached_pass;
  } else {
    return std::nullopt;
  }
}

void MPDDisplay::set_cached_pass(std::string pass) {
  cached_pass = pass;
  flags.set(4);
  flags.reset(3);
}

void MPDDisplay::set_failed_auth() { flags.set(5); }

void MPDDisplay::clear_cached_pass() {
  cached_pass.clear();
  flags.reset(4);
}

float MPDDisplay::scaled_font_size(const Args &args) {
  const auto &flags = args.get_flags();
  if (flags.test(20) && flags.test(21)) {
    // scale by max(width, height)
    const int width = GetScreenWidth();
    const int height = GetScreenHeight();

    return std::ceil(TEXT_DEFAULT_SIZE_F *
                     (width > height ? static_cast<float>(width) / 800.0F
                                     : static_cast<float>(height) / 600.0F));
  } else if (!flags.test(20) && flags.test(21)) {
    // scale by min(width, height)
    const int width = GetScreenWidth();
    const int height = GetScreenHeight();

    return std::ceil(TEXT_DEFAULT_SIZE_F *
                     (width < height ? static_cast<float>(width) / 800.0F
                                     : static_cast<float>(height) / 600.0F));
  } else if (!flags.test(20) && !flags.test(21)) {
    // scale by width
    return std::ceil(TEXT_DEFAULT_SIZE_F *
                     static_cast<float>(GetScreenWidth()) / 800.0F);
  } else /* if (flags.test(20) && !flags.test(21)) */ {
    // scale by height. Last possible case, no need to check flags again.
    return std::ceil(TEXT_DEFAULT_SIZE_F *
                     static_cast<float>(GetScreenHeight()) / 600.0F);
  }
}

void MPDDisplay::update_remaining_texts(const MPDClient &cli,
                                        const Args &args) {
  auto now = std::chrono::steady_clock::now();
  double duration = cli.get_song_duration();
  int64_t duration_i = static_cast<int64_t>(duration);
  auto [elapsed, time_point] = cli.get_elapsed_time();

  auto time_diff = now - time_point;
  double time_diff_seconds =
      static_cast<double>(time_diff.count()) *
      static_cast<double>(decltype(time_diff)::period::num) /
      static_cast<double>(decltype(time_diff)::period::den);

  double remaining = std::round(duration - elapsed - time_diff_seconds);

  int64_t remaining_i = static_cast<int64_t>(remaining);
  int64_t percentage =
      duration_i > 0 ? 100 * (duration_i - remaining_i) / duration_i : 0;

  if (!args.get_flags().test(12) && !args.get_flags().test(5)) {
    if (remaining_i >= 60) {
      remaining_time = std::format("{}:{:02} {}%", remaining_i / 60,
                                   remaining_i % 60, percentage);
    } else {
      remaining_time =
          std::to_string(remaining_i) + " " + std::to_string(percentage) + "%";
    }
  } else if (args.get_flags().test(5) && !args.get_flags().test(12)) {
    if (remaining_i >= 60) {
      remaining_time =
          std::format("{}:{:02}", remaining_i / 60, remaining_i % 60);
    } else {
      remaining_time = std::to_string(remaining_i);
    }
  } else if (args.get_flags().test(12) && !args.get_flags().test(5)) {
    remaining_time = std::to_string(percentage) + "%";
  } else {
    remaining_time.clear();
  }

  std::shared_ptr<Font> default_font = get_default_font();
  Vector2 text_size;
  const float cached_scaled_font_size = scaled_font_size(args);
  if (args.get_flags().test(18)) {
    text_size = MeasureTextEx(
        args.get_flags().test(13) ? GetFontDefault() : *default_font,
        this->remaining_time.c_str(),
        cached_scaled_font_size * args.get_remaining_font_scale_factor(),
        cached_scaled_font_size * args.get_remaining_font_scale_factor() /
            10.0F);
  } else {
    text_size = MeasureTextEx(
        args.get_flags().test(13) ? GetFontDefault() : *default_font,
        this->remaining_time.c_str(),
        cached_scaled_font_size * args.get_font_scale_factor(),
        cached_scaled_font_size * args.get_font_scale_factor() / 10.0F);
  }

  remaining_width = static_cast<int>(std::ceil(text_size.x));
  remaining_height = static_cast<int>(std::ceil(text_size.y));

  if (args.get_flags().test(15)) {
    remaining_x = GetScreenWidth() - remaining_width;
  } else {
    remaining_x = 0;
  }
}

void MPDDisplay::update_draw_texts(const MPDClient &cli, const Args &args) {
  const int width = GetScreenWidth();
  int y_offset = args.is_y_offset_from_top()
                     ? static_cast<int>(args.get_y_offset() + 0.5F)
                     : static_cast<int>(static_cast<float>(GetScreenHeight()) -
                                        args.get_y_offset() + 0.5F);

  std::shared_ptr<Font> default_font = get_default_font();

  if (!args.get_flags().test(4) && !cli.get_song_filename().empty()) {
    Font font = *default_font;
    load_draw_text_font(cli.get_song_filename(), TEXT_FILENAME, args);
    if (!draw_cached_filename.empty() && !flags.test(14)) {
      auto fiter = fonts.find(TEXT_FILENAME);
      if (fiter != fonts.end()) {
        font = *fiter->second.get();
      }
      filename_size = scaled_font_size(args) * args.get_font_scale_factor();
      Vector2 text_size;
      do {
        text_size = MeasureTextEx(font, draw_cached_filename.c_str(),
                                  static_cast<float>(filename_size),
                                  static_cast<float>(filename_size) / 10.0F);
        if (text_size.x > static_cast<float>(width)) {
          --filename_size;
        }
        filename_width = std::ceil(text_size.x);
        filename_height = std::ceil(text_size.y);
      } while (text_size.x > static_cast<float>(width) && filename_size > 1.0F);

      if (args.is_y_offset_from_top()) {
        filename_y = y_offset;
        y_offset += static_cast<int>(filename_height);
      } else {
        y_offset -= static_cast<int>(filename_height);
        filename_y = y_offset;
      }

      if (args.get_flags().test(15)) {
        filename_x = width - static_cast<int>(filename_width);
      } else {
        filename_x = 0;
      }

      flags.set(14);
    }
  }

  if (!args.get_flags().test(3) && !cli.get_song_album().empty()) {
    Font font = *default_font;
    load_draw_text_font(cli.get_song_album(), TEXT_ALBUM, args);
    if (!draw_cached_album.empty() && !flags.test(13)) {
      auto fiter = fonts.find(TEXT_ALBUM);
      if (fiter != fonts.end()) {
        font = *fiter->second.get();
      }
      album_size = scaled_font_size(args) * args.get_font_scale_factor();
      Vector2 text_size;
      do {
        text_size = MeasureTextEx(font, draw_cached_album.c_str(),
                                  static_cast<float>(album_size),
                                  static_cast<float>(album_size) / 10.0F);
        if (text_size.x > static_cast<float>(width)) {
          --album_size;
        }
        album_width = std::ceil(text_size.x);
        album_height = std::ceil(text_size.y);
      } while (text_size.x > static_cast<float>(width) && album_size > 1.0F);

      if (args.is_y_offset_from_top()) {
        album_y = y_offset;
        y_offset += static_cast<int>(album_height);
      } else {
        y_offset -= static_cast<int>(album_height);
        album_y = y_offset;
      }

      if (args.get_flags().test(15)) {
        album_x = width - static_cast<int>(album_width);
      } else {
        album_x = 0;
      }

      flags.set(13);
    }
  }

  if (!args.get_flags().test(2) && !cli.get_song_artist().empty()) {
    Font font = *default_font;
    load_draw_text_font(cli.get_song_artist(), TEXT_ARTIST, args);
    if (!draw_cached_artist.empty() && !flags.test(12)) {
      auto fiter = fonts.find(TEXT_ARTIST);
      if (fiter != fonts.end()) {
        font = *fiter->second.get();
      }
      artist_size = scaled_font_size(args) * args.get_font_scale_factor();
      Vector2 text_size;
      do {
        text_size = MeasureTextEx(font, draw_cached_artist.c_str(),
                                  static_cast<float>(artist_size),
                                  static_cast<float>(artist_size) / 10.0F);
        if (text_size.x > static_cast<float>(width)) {
          --artist_size;
        }
        artist_width = std::ceil(text_size.x);
        artist_height = std::ceil(text_size.y);
      } while (text_size.x > static_cast<float>(width) && artist_size > 1.0F);

      if (args.is_y_offset_from_top()) {
        artist_y = y_offset;
        y_offset += static_cast<int>(artist_height);
      } else {
        y_offset -= static_cast<int>(artist_height);
        artist_y = y_offset;
      }

      if (args.get_flags().test(15)) {
        artist_x = width - static_cast<int>(artist_width);
      } else {
        artist_x = 0;
      }

      flags.set(12);
    }
  }

  if (!args.get_flags().test(1) && !cli.get_song_title().empty()) {
    Font font = *default_font;
    load_draw_text_font(cli.get_song_title(), TEXT_TITLE, args);
    if (!draw_cached_title.empty() && !flags.test(11)) {
      auto fiter = fonts.find(TEXT_TITLE);
      if (fiter != fonts.end()) {
        font = *fiter->second.get();
      }
      title_size = scaled_font_size(args) * args.get_font_scale_factor();
      Vector2 text_size;
      do {
        text_size = MeasureTextEx(font, draw_cached_title.c_str(),
                                  static_cast<float>(title_size),
                                  static_cast<float>(title_size) / 10.0F);
        if (text_size.x > static_cast<float>(width)) {
          --title_size;
        }
        title_width = std::ceil(text_size.x);
        title_height = std::ceil(text_size.y);
      } while (text_size.x > static_cast<float>(width) && title_size > 1.0F);

      if (args.is_y_offset_from_top()) {
        title_y = y_offset;
        y_offset += static_cast<int>(title_height);
      } else {
        y_offset -= static_cast<int>(title_height);
        title_y = y_offset;
      }

      if (args.get_flags().test(15)) {
        title_x = width - static_cast<int>(title_width);
      } else {
        title_x = 0;
      }

      flags.set(11);
    }
  }

  if (flags.test(15)) {
    if (args.is_y_offset_from_top()) {
      remaining_y = y_offset;
    } else {
      remaining_y = y_offset - remaining_height;
    }
    flags.reset(15);
  }
}

void MPDDisplay::draw_draw_texts(const MPDClient &cli, const Args &args) {
  if (cli.get_play_state() == "stop") {
    if (args.get_bg_grayscale() < 128) {
      DrawText("MPD is stopped", 0, 0, STATUS_TEXT_SIZE, WHITE);
    } else {
      DrawText("MPD is stopped", 0, 0, STATUS_TEXT_SIZE, BLACK);
    }
  } else if (cli.get_play_state() == "pause") {
    if (args.get_bg_grayscale() < 128) {
      DrawText("MPD is paused", 0, 0, STATUS_TEXT_SIZE, WHITE);
    } else {
      DrawText("MPD is paused", 0, 0, STATUS_TEXT_SIZE, BLACK);
    }
  } else {
    unsigned char opacity =
        static_cast<unsigned char>(args.get_text_bg_opacity() * 255);

    std::shared_ptr<Font> default_font = get_default_font();

    const std::unique_ptr<Color> &fg_color = args.get_text_fg_color();
    const std::unique_ptr<Color> &bg_color = args.get_text_bg_color();

    if (!remaining_time.empty()) {
      DrawRectangle(remaining_x, remaining_y, remaining_width, remaining_height,
                    bg_color ? *bg_color : Color{0, 0, 0, opacity});
      const float cached_scaled_font_size = scaled_font_size(args);
      if (args.get_flags().test(18)) {
        DrawTextEx(
            args.get_flags().test(13) ? GetFontDefault() : *default_font,
            remaining_time.c_str(),
            {static_cast<float>(remaining_x), static_cast<float>(remaining_y)},
            cached_scaled_font_size * args.get_remaining_font_scale_factor(),
            cached_scaled_font_size * args.get_remaining_font_scale_factor() /
                10.0F,
            fg_color ? *fg_color : WHITE);
      } else {
        DrawTextEx(
            args.get_flags().test(13) ? GetFontDefault() : *default_font,
            remaining_time.c_str(),
            {static_cast<float>(remaining_x), static_cast<float>(remaining_y)},
            cached_scaled_font_size * args.get_font_scale_factor(),
            cached_scaled_font_size * args.get_font_scale_factor() / 10.0F,
            fg_color ? *fg_color : WHITE);
      }
    }
    if (!args.get_flags().test(1) && !draw_cached_title.empty()) {
      Font font = *default_font;
      if (auto fiter = fonts.find(TEXT_TITLE); fiter != fonts.end()) {
        font = *fiter->second.get();
      }
      DrawRectangle(title_x, title_y, static_cast<int>(title_width),
                    static_cast<int>(title_height),
                    bg_color ? *bg_color : Color{0, 0, 0, opacity});
      DrawTextEx(font, draw_cached_title.c_str(),
                 {static_cast<float>(title_x), static_cast<float>(title_y)},
                 title_size, title_size / 10.0F, fg_color ? *fg_color : WHITE);
    }

    if (!args.get_flags().test(2) && !draw_cached_artist.empty()) {
      Font font = *default_font;
      if (auto fiter = fonts.find(TEXT_ARTIST); fiter != fonts.end()) {
        font = *fiter->second.get();
      }
      DrawRectangle(artist_x, artist_y, static_cast<int>(artist_width),
                    static_cast<int>(artist_height),
                    bg_color ? *bg_color : Color{0, 0, 0, opacity});
      DrawTextEx(font, draw_cached_artist.c_str(),
                 {static_cast<float>(artist_x), static_cast<float>(artist_y)},
                 artist_size, artist_size / 10.0F,
                 fg_color ? *fg_color : WHITE);
    }

    if (!args.get_flags().test(3) && !draw_cached_album.empty()) {
      Font font = *default_font;
      if (auto fiter = fonts.find(TEXT_ALBUM); fiter != fonts.end()) {
        font = *fiter->second.get();
      }
      DrawRectangle(album_x, album_y, static_cast<int>(album_width),
                    static_cast<int>(album_height),
                    bg_color ? *bg_color : Color{0, 0, 0, opacity});
      DrawTextEx(font, draw_cached_album.c_str(),
                 {static_cast<float>(album_x), static_cast<float>(album_y)},
                 album_size, album_size / 10.0F, fg_color ? *fg_color : WHITE);
    }

    if (!args.get_flags().test(4) && !draw_cached_filename.empty()) {
      Font font = *default_font;
      if (auto fiter = fonts.find(TEXT_FILENAME); fiter != fonts.end()) {
        font = *fiter->second.get();
      }
      DrawRectangle(filename_x, filename_y, static_cast<int>(filename_width),
                    static_cast<int>(filename_height),
                    bg_color ? *bg_color : Color{0, 0, 0, opacity});
      DrawTextEx(
          font, draw_cached_filename.c_str(),
          {static_cast<float>(filename_x), static_cast<float>(filename_y)},
          filename_size, filename_size / 10.0F, fg_color ? *fg_color : WHITE);
    }
  }
}

std::shared_ptr<Font> MPDDisplay::get_default_font() {
  if (!default_font) {
    return raylib_default_font;
  }

  return default_font;
}

void MPDDisplay::load_draw_text_font(const std::string &text, TextType type,
                                     const Args &args) {
  if (text.empty()) {
    return;
  }
  switch (type) {
    case TEXT_TITLE:
      if (flags.test(7)) {
        return;
      }
      break;
    case TEXT_ARTIST:
      if (flags.test(8)) {
        return;
      }
      break;
    case TEXT_ALBUM:
      if (flags.test(9)) {
        return;
      }
      break;
    case TEXT_FILENAME:
      if (flags.test(10)) {
        return;
      }
      break;
  }

  std::string filename;
  if (args.get_flags().test(10)) {
    filename = args.get_default_font_filename();
  } else if (helper_str_is_ascii(text) && args.get_flags().test(11)) {
    filename = args.get_default_font_filename();
  } else {
    filename = helper_unicode_font_fetch(
        text, args.get_font_blacklist_strings(),
        args.get_font_whitelist_strings(), args.get_default_font_filename());
  }

  FontWrapper font{};
  if (filename.empty()) {
    if (!args.get_default_font_filename().empty()) {
      font = FontWrapper(args.get_default_font_filename(), text);
    }
  } else {
    font = FontWrapper(filename, text);
  }

  if (font.get() == nullptr) {
    font = FontWrapper();
    if (font.get() == nullptr) {
      LOG_PRINT(level, LogLevel::ERROR,
                "ERROR: Failed to find font and failed to set Raylib's font!");
      fonts.erase(type);
      switch (type) {
        case TEXT_TITLE:
          flags.set(7);
          draw_cached_title = text;
          return;
        case TEXT_ARTIST:
          flags.set(8);
          draw_cached_artist = text;
          return;
        case TEXT_ALBUM:
          flags.set(9);
          draw_cached_album = text;
          return;
        case TEXT_FILENAME:
          flags.set(10);
          draw_cached_filename = text;
          return;
      }
    }
  }

  if (font.is_default()) {
    LOG_PRINT(level, LogLevel::WARNING,
              "WARNING: Failed to find font for text, defaulting to Raylib's "
              "font...");
  }

  fonts.erase(type);
  fonts.insert(std::make_pair<int, FontWrapper>(type, std::move(font)));

  switch (type) {
    case TEXT_TITLE:
      flags.set(7);
      draw_cached_title = text;
      break;
    case TEXT_ARTIST:
      flags.set(8);
      draw_cached_artist = text;
      break;
    case TEXT_ALBUM:
      flags.set(9);
      draw_cached_album = text;
      break;
    case TEXT_FILENAME:
      flags.set(10);
      draw_cached_filename = text;
      break;
  }
}
