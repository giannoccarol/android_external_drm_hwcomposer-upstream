/*
 * Copyright (C) 2025 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#pragma once

#include <cstddef>
#include <cstdint>
#include <tuple>
#include <vector>

#include "compositor/CompositionPlanner.h"

namespace android::drm_hwcomposer {

enum class CompositionType;
class ICompositorDisplay;
class HwcLayer;

// Implementation of CompositionPlanner built on top of upstream drm uAPI.
class GenericCompositionPlanner : public CompositionPlanner {
 public:
  ~GenericCompositionPlanner() override = default;
  ValidationResult ValidateDisplay(const ICompositorDisplay* display) override;

 private:
  static std::tuple<size_t, size_t> GetClientLayers(
      const ICompositorDisplay* display,
      const std::vector<const HwcLayer*>& layers, bool use_cursor_plane,
      bool turn_windows, size_t max_planes);
  static bool IsClientLayer(const ICompositorDisplay* display,
                            const HwcLayer* layer, bool turn_windows);

  static CompositionTypeMap GetCompositionTypes(
      const std::vector<const HwcLayer*>& layers, size_t client_first_z,
      size_t client_size, bool use_cursor_plane);
  static bool HardwareSupportsLayerType(CompositionType comp_type);
  static uint32_t CalcPixOps(const std::vector<const HwcLayer*>& layers,
                             size_t first_z, size_t size);
  static std::tuple<size_t, size_t> GetExtraClientRange(
      const std::vector<const HwcLayer*>& layers, size_t client_start,
      size_t client_size, bool use_cursor_plane, size_t max_planes);

  // A display controller can have more planes than it blends at once: the
  // last stack that was refused with all of them, how many it took, and for
  // how many more frames to start from there.
  static constexpr int kLimitedFrames = 120;
  std::vector<const HwcLayer*> limited_layers_;
  size_t limited_planes_ = 0;
  int limited_frames_ = 0;
};

}  // namespace android::drm_hwcomposer
