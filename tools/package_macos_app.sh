#!/usr/bin/env bash
set -euo pipefail

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BINARY="${REPO_ROOT}/bin/bolu.macos.editor.arm64"
TEMPLATE_APP="${REPO_ROOT}/misc/dist/macos_tools.app"
DIST_DIR="${REPO_ROOT}/dist"
APP_BUNDLE="${DIST_DIR}/Bolu.app"
DMG_STAGING="${DIST_DIR}/dmg_staging"
DMG_OUT="${DIST_DIR}/Bolu-0.1.0-macos-arm64.dmg"
INSTALL_APP="${INSTALL_APP:-1}"

if [[ ! -f "${BINARY}" ]]; then
  echo "Error: Bolu editor binary not found at ${BINARY}" >&2
  echo "Build it first with SCons." >&2
  exit 1
fi

mkdir -p "${DIST_DIR}"
rm -rf "${APP_BUNDLE}" "${DMG_STAGING}" "${DMG_OUT}"

echo "[1/4] Assembling ${APP_BUNDLE}..."
cp -R "${TEMPLATE_APP}" "${APP_BUNDLE}"
mkdir -p "${APP_BUNDLE}/Contents/MacOS"
cp "${BINARY}" "${APP_BUNDLE}/Contents/MacOS/Bolu"
chmod +x "${APP_BUNDLE}/Contents/MacOS/Bolu"

# Remove legacy Godot icon asset catalog so macOS uses Bolu.icns cleanly
rm -f "${APP_BUNDLE}/Contents/Resources/Assets.car"
rm -f "${APP_BUNDLE}/Contents/Resources/GodotLG.icns"

echo "[2/4] Ad-hoc signing ${APP_BUNDLE}..."
codesign --force --deep --sign - "${APP_BUNDLE}"

echo "[3/4] Creating distributable DMG at ${DMG_OUT}..."
mkdir -p "${DMG_STAGING}"
cp -R "${APP_BUNDLE}" "${DMG_STAGING}/Bolu.app"
ln -s /Applications "${DMG_STAGING}/Applications"
hdiutil create \
  -volname "Bolu Engine 0.1.0" \
  -srcfolder "${DMG_STAGING}" \
  -ov \
  -format UDZO \
  "${DMG_OUT}"
rm -rf "${DMG_STAGING}"

if [[ "${INSTALL_APP}" == "1" ]]; then
  echo "[4/4] Installing Bolu.app to /Applications/Bolu.app..."
  rm -rf "/Applications/Bolu.app"
  cp -R "${APP_BUNDLE}" "/Applications/Bolu.app"
  # Touch so LaunchServices picks up the new Bolu icon immediately
  touch "/Applications/Bolu.app"
  echo "Installed: /Applications/Bolu.app"
fi

echo "Done! Standalone app: ${APP_BUNDLE}"
echo "Installer DMG:       ${DMG_OUT}"
