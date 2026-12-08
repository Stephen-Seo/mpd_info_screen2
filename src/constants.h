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

#ifndef SEODISPARATE_COM_MPD_INFO_SCREEN_2_CONSTANTS_H_
#define SEODISPARATE_COM_MPD_INFO_SCREEN_2_CONSTANTS_H_

#include <chrono>
#include <iostream>

#include "print_helper.h"

constexpr int TARGET_FPS = 5;
constexpr int PPROMPT_FPS = 60;
constexpr size_t READ_BUF_SIZE = 1024 * 1024;
constexpr size_t READ_BUF_SIZE_SMALL = 1024;
constexpr size_t MPD_BINARY_LIMIT = READ_BUF_SIZE - 100;
constexpr std::chrono::milliseconds LOOP_SLEEP_TIME =
    std::chrono::milliseconds(10);
constexpr std::chrono::milliseconds UPDATE_INFO_INTERVAL =
    std::chrono::milliseconds(3000);
constexpr std::chrono::seconds DEBUG_PRINT_INFO_INTERVAL =
    std::chrono::seconds(5);
constexpr std::chrono::seconds MPD_CLI_READ_TIMEOUT = std::chrono::seconds(2);
constexpr std::chrono::seconds MPD_CLI_WRITE_TIMEOUT = MPD_CLI_READ_TIMEOUT;
constexpr std::chrono::milliseconds MPD_CLI_READ_BINARY_WAIT =
    std::chrono::milliseconds(1);
constexpr int DISPLAY_BG_OPACITY = 200;
constexpr int TEXT_LOAD_SIZE = 96;
constexpr int TEXT_DEFAULT_SIZE = 48;
constexpr float TEXT_DEFAULT_SIZE_F = TEXT_DEFAULT_SIZE;
constexpr int STATUS_TEXT_SIZE = 12;
constexpr std::chrono::milliseconds REFRESH_DURATION =
    std::chrono::milliseconds(500);
constexpr unsigned char CLEAR_BG_COLOR_RGB = 20;
constexpr float FONT_SCALE_FACTOR_MAX = 10.0F;
constexpr std::chrono::seconds RECONNECT_INTERVAL = std::chrono::seconds(5);
constexpr int MAX_RECONNECT_ATTEMPTS = 5;
constexpr int MAX_IMAGE_LOAD_FAILURE = 5;
constexpr std::chrono::minutes RECONNECT_PROMPT_TIMEOUT =
    std::chrono::minutes(1);

#define LOG_PRINT(setting, level, msg, ...)               \
  if (log_level_can_log(setting, level)) {                \
    PrintHelper::println(msg __VA_OPT__(, ) __VA_ARGS__); \
    std::cout.flush();                                    \
  }

enum class LogLevel { SILENT, ERROR, WARNING, DEBUG, VERBOSE };

extern bool log_level_can_log(LogLevel setting, LogLevel level);

constexpr std::string log_level_to_str(LogLevel level) {
  switch (level) {
    case LogLevel::SILENT:
      return "SILENT";
    case LogLevel::ERROR:
      return "ERROR";
    case LogLevel::WARNING:
      return "WARNING";
    case LogLevel::DEBUG:
      return "DEBUG";
    case LogLevel::VERBOSE:
      return "VERBOSE";
    default:
      return "UNKNOWN";
  }
}

#endif
