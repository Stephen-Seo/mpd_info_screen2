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

#ifndef SEODISPARATE_COM_MPD_INFO_SCREEN_2_MPD_DISPLAY_H_
#define SEODISPARATE_COM_MPD_INFO_SCREEN_2_MPD_DISPLAY_H_

// standard library includes
#include <bitset>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>

// local includes
#include "constants.h"

// forward declarations
class Args;
class MPDClient;
struct Texture;
struct Font;

class FontWrapper {
 public:
  FontWrapper(std::string filename, std::string text);
  FontWrapper();
  ~FontWrapper();

  // disallow copy
  FontWrapper(const FontWrapper &) = delete;
  FontWrapper &operator=(const FontWrapper &) = delete;

  // allow move
  FontWrapper(FontWrapper &&);
  FontWrapper &operator=(FontWrapper &&);

  const Font *get() const;

  bool is_default() const;

 private:
  std::unique_ptr<Font> font;
  // 0 - Faux font: return Raylib default font on "get()"
  std::bitset<32> flags;
};

class MPDDisplay {
 private:
  enum TextType { TEXT_TITLE = 0, TEXT_ARTIST, TEXT_ALBUM, TEXT_FILENAME };

 public:
  MPDDisplay(const std::bitset<64> &args_flags, LogLevel level);
  ~MPDDisplay();

  // no copy
  MPDDisplay(const MPDDisplay &) = delete;
  MPDDisplay &operator=(const MPDDisplay &) = delete;

  // allow move
  MPDDisplay(MPDDisplay &&);
  MPDDisplay &operator=(MPDDisplay &&);

  void update(MPDClient &, const Args &);
  void draw(const MPDClient &, const Args &);

  void request_reposition_texture(const Args &);

  void request_password_prompt();
  std::optional<std::string> fetch_prompted_pass();
  void set_cached_pass(std::string pass);
  void set_failed_auth();
  void clear_cached_pass();

  static float scaled_font_size(const Args &);

 private:
  LogLevel level;
  // 0 - refresh font data
  // 1 - need to refetch texture
  // 2 - need to refresh texture positioning
  // 3 - prompt for password
  // 4 - has password
  // 5 - failed auth
  // 6 - attempted load default font
  // 7 - loaded/failed title font
  // 8 - loaded/failed artist font
  // 9 - loaded/failed album font
  // 10 - loaded/failed filename font
  // 11 - title MeasureTextEx loaded
  // 12 - artist MeasureTextEx loaded
  // 13 - album MeasureTextEx loaded
  // 14 - filename MeasureTextEx loaded
  // 15 - MeasureTextEx re-measure requested
  // 16 - H toggle - display text enabled
  // 17 - image loading failed
  std::bitset<64> flags;
  std::unique_ptr<Texture> texture;
  std::shared_ptr<Font> raylib_default_font;
  std::shared_ptr<Font> default_font;
  std::string cached_filename;
  std::string draw_cached_filename;
  std::string draw_cached_title;
  std::string draw_cached_album;
  std::string draw_cached_artist;
  std::string cached_pass;
  std::string display_pass;
  std::string remaining_time;
  std::unordered_map<int, FontWrapper> fonts;
  std::chrono::steady_clock::time_point refresh_timepoint;
  float texture_scale;
  float texture_x;
  float texture_y;
  int remaining_width;
  int remaining_height;
  int remaining_x;
  int remaining_y;
  int title_x;
  int title_y;
  float title_width;
  float title_height;
  float title_size;
  float artist_width;
  float artist_height;
  float artist_size;
  int artist_x;
  int artist_y;
  float album_width;
  float album_height;
  float album_size;
  int album_x;
  int album_y;
  float filename_width;
  float filename_height;
  float filename_size;
  int filename_x;
  int filename_y;
  int img_load_fail_count;

  void update_remaining_texts(const MPDClient &, const Args &);
  void update_draw_texts(const MPDClient &, const Args &);
  void draw_draw_texts(const MPDClient &, const Args &);

  std::shared_ptr<Font> get_default_font();

  void load_draw_text_font(const std::string &text, TextType type,
                           const Args &);
};

#endif
