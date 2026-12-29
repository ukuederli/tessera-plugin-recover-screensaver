#pragma once
#include "esphome/core/component.h"
#include "esphome/components/light/light_state.h"
#include "esphome/components/output/float_output.h"
#include "esphome/components/smart_display/plugin_api.h"

namespace esphome::recover_screensaver {

// The plugin, and the one owner of the darkness: it holds the backlight's output at 0 while the saver is on the glass.
// The light on it keeps its own level all the while, so the screen's standby notices nothing.
class RecoverScreensaver : public Component, public tessera::Plugin {
 public:
  void set_output(output::FloatOutput *output) { output_ = output; }
  void set_light(light::LightState *light) { light_ = light; }

  void setup() override;
  void loop() override;
  float get_setup_priority() const override { return setup_priority::DATA; }
  void before_update() override { release(); }  // an update lights the glass

  void darken();
  void release_soon();  // once the page is drawn, so a waking screen shows no flash of the pattern

 private:
  void release();

  output::FloatOutput *output_{};
  light::LightState *light_{};
  float least_ = 0, most_ = 1;  // the output's own limits, to give back
  bool dark_ = false, leaving_ = false;
  uint32_t left_at_ = 0;
};

// Random colours, pixel by pixel, over the whole glass.
class PatternSaver : public tessera::Saver {
 public:
  explicit PatternSaver(RecoverScreensaver *plugin) : plugin_(plugin) {}
  ~PatternSaver() override;
  void show(const tessera::SaverContext &c) override;
  void on_tick(uint32_t epoch) override;

 private:
  void next_pattern();

  RecoverScreensaver *plugin_;
  tessera::List<uint16_t> pixels_;  // one square, repeated over the glass
  lv_image_dsc_t image_{};
  lv_obj_t *glass_{};
  uint32_t random_ = 0, every_ms_ = 0, changed_at_ = 0;
  bool opposite_ = false;  // the next pattern is the opposite of this one
};

}  // namespace esphome::recover_screensaver
