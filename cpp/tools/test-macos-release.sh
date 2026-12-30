#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/../.."
work="$PWD/build/macos-check"
mkdir -p "$work"
archive="releases/Phase-Distorter-$(cat VERSION)-macos-universal.zip"
test -f "$archive"
unzip -qo "$archive" -d "$work"
app="$work/$(basename "$archive" .zip)/Phase Distorter.app"
codesign --verify --deep --strict --verbose=2 "$app"
"$app/Contents/MacOS/Phase Distorter" --help
tar -xzf build/macos-release/macos-verification.tar.gz -C "$work"
export DYLD_LIBRARY_PATH="$app/Contents/Frameworks"
if [ "${EB_MACOS_REBUILD_VIDEO_TESTS:-0}" = 1 ]; then
    bash cpp/tools/debug/build-macos-video-test.sh "$app" "$work/verification/video_tests"
fi
status=0
for target in msu_audio_tests desktop_support_tests frame_pacer_tests presentation_scheduler_tests \
    presentation_pipeline_tests frame_interpolator_tests video_tests debug_panel_tests direct_scene_video_tests; do
    echo "Testing $target on $(uname -m)"
    if ! "$work/verification/$target"; then status=1; fi
done
exit "$status"
