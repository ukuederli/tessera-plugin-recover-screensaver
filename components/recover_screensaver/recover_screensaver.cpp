#include "recover_screensaver.h"
#include "esphome/core/hal.h"
#include "esphome/core/helpers.h"
#include "esphome/core/log.h"
#include <algorithm>
#include <cmath>

namespace esphome::recover_screensaver {

static const char *const TAG = "recover_screensaver";

// The waking screen draws its page in this time, behind a glass that is still dark.
static constexpr uint32_t PAGE_MS = 150;

// ---- the backlight ----

void RecoverScreensaver::setup() {
  add_saver("pattern", tessera::SaverStep::OWN, [this]() { return new PatternSaver(this); });
}

void RecoverScreensaver::darken() {
  leaving_ = false;
  if (dark_) return;
  least_ = output_->get_min_power();
  most_ = output_->get_max_power();
  output_->set_min_power(0);
  output_->set_max_power(0);  // whatever level the standby asks for now, the output gives 0
  output_->set_level(0);
  dark_ = true;
  ESP_LOGI(TAG, "Backlight off, pattern on the glass");
}

void RecoverScreensaver::release_soon() {
  if (!dark_) return;
  leaving_ = true;
  left_at_ = millis();
}

void RecoverScreensaver::release() {
  leaving_ = false;
  if (!dark_) return;
  dark_ = false;
  output_->set_max_power(most_);
  output_->set_min_power(least_);
  // The level the light has by now, with its own gamma: the light writes it by itself only when it changes.
  const auto &now = light_->current_values;
  if (now.is_on()) output_->set_level(std::pow(now.get_brightness(), light_->get_gamma_correct()));
  ESP_LOGI(TAG, "Backlight given back");
}

void RecoverScreensaver::loop() {
  if (leaving_ && millis() - left_at_ >= PAGE_MS) release();
}

// ---- the pattern ----

PatternSaver::~PatternSaver() { plugin_->release_soon(); }

void PatternSaver::show(const tessera::SaverContext &c) {
  every_ms_ = static_cast<uint32_t>(std::clamp(c.options["minutes"] | 15, 1, 240)) * 60000u;
  const bool dark = c.options["dark"] | true;
  random_ = random_uint32() | 1u;

  const int side = tessera::ui::pictures() ? 128 : 64;  // 32 KB in PSRAM, or 8 KB on a board without it
  pixels_.resize(side * side);
  image_.header.magic = LV_IMAGE_HEADER_MAGIC;
  image_.header.cf = LV_COLOR_FORMAT_RGB565;
  image_.header.w = side;
  image_.header.h = side;
  image_.header.stride = side * 2;
  image_.data = reinterpret_cast<const uint8_t *>(pixels_.data());
  image_.data_size = pixels_.size() * 2;
  next_pattern();

  glass_ = tessera::ui::block(c.parent, theme::BUTTON);
  lv_obj_set_pos(glass_, 0, 0);
  lv_obj_set_size(glass_, c.width, c.height);
  lv_obj_set_style_radius(glass_, 0, 0);
  lv_obj_set_style_bg_image_src(glass_, &image_, 0);
  lv_obj_set_style_bg_image_tiled(glass_, true, 0);
  if (dark) plugin_->darken();
}

void PatternSaver::next_pattern() {
  // Every second pattern is the opposite of the one before, so over the two each pixel stood on both sides of grey for
  // the same time. The ones between are new.
  for (auto &pixel : pixels_) {
    if (opposite_) {
      pixel = static_cast<uint16_t>(~pixel);
      continue;
    }
    random_ ^= random_ << 13;
    random_ ^= random_ >> 17;
    random_ ^= random_ << 5;
    pixel = static_cast<uint16_t>(random_ >> 8);
  }
  opposite_ = !opposite_;
  changed_at_ = millis();
}

void PatternSaver::on_tick(uint32_t epoch) {
  if (millis() - changed_at_ < every_ms_) return;
  next_pattern();
  lv_obj_invalidate(glass_);
}

}  // namespace esphome::recover_screensaver
