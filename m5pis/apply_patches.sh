#!/bin/bash
# Copyright (c) 2026 Diemit <598757652@qq.com>
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

find_project_root() {
  local dir="$SCRIPT_DIR"
  while [ "$dir" != "/" ]; do
    if [ -d "$dir/build" ] && [ -d "$dir/foundation" ] && [ -d "$dir/vendor" ]; then
      printf '%s\n' "$dir"
      return 0
    fi
    dir="$(dirname "$dir")"
  done
  return 1
}

PROJECT_ROOT="$(find_project_root || true)"
if [ -z "$PROJECT_ROOT" ]; then
  echo "Error: could not locate the source root." >&2
  exit 1
fi

declare -a PATCH_SPECS=(
  "build|patches/build/0001-m5pis-add-ubi-rootfs-support.patch"
  "drivers/hdf_core|patches/drivers/hdf_core/0001-m5pis-adapt-ft6336-touch.patch"
  "foundation/window/window_manager_lite|patches/foundation/window/window_manager_lite/0001-m5pis-clip-wms-flush-region.patch"
  "third_party/toybox|patches/third_party/toybox/0001-m5pis-use-lexists-for-toybox-links.patch"
  "foundation/multimedia/audio_lite|patches/foundation/multimedia/audio_lite/0001-m5pis-use-board-adapter-media-sdk.patch"
  "foundation/multimedia/camera_lite|patches/foundation/multimedia/camera_lite/0001-m5pis-use-board-adapter-media-sdk.patch"
  "foundation/multimedia/media_lite|patches/foundation/multimedia/media_lite/0001-m5pis-use-board-adapter-media-sdk.patch"
)

apply_patch_file() {
  local repo_rel="$1"
  local patch_rel="$2"
  local repo_dir="$PROJECT_ROOT/$repo_rel"
  local patch_path="$SCRIPT_DIR/$patch_rel"

  if [ ! -d "$repo_dir" ]; then
    echo "Error: target repo does not exist: $repo_dir" >&2
    exit 1
  fi

  if [ ! -f "$patch_path" ]; then
    echo "Error: patch file does not exist: $patch_path" >&2
    exit 1
  fi

  echo "Applying $patch_rel -> $repo_rel"

  if git -C "$repo_dir" apply --reverse --check "$patch_path" >/dev/null 2>&1; then
    echo "  already applied, skipping."
    return 0
  fi

  if ! git -C "$repo_dir" apply --check "$patch_path" >/dev/null 2>&1; then
    echo "Error: patch cannot be applied cleanly: $patch_rel" >&2
    exit 1
  fi

  git -C "$repo_dir" apply --whitespace=nowarn "$patch_path"
  echo "  applied."
}

echo "Project root: $PROJECT_ROOT"

for spec in "${PATCH_SPECS[@]}"; do
  IFS='|' read -r repo_rel patch_rel <<< "$spec"
  apply_patch_file "$repo_rel" "$patch_rel"
done

echo "All patches processed successfully."
