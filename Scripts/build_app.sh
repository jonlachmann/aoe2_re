#!/bin/sh
# Pack the native game as a Mac app: build/app/Age of Empires II Native.app and a .zip of it to copy to another Mac.
# Run Scripts/build_matched.sh first. The app holds no game files; it asks for the installation on its first start
# (Source/platform/install.cpp). It is signed for this machine only (ad hoc): another Mac asks before it opens it.
set -e
R=$(cd "$(dirname "$0")/.." && pwd); BIN=$R/build/matched/aoe_native; OUT=$R/build/app
NAME="Age of Empires II Native"; APP="$OUT/$NAME.app"; C="$APP/Contents"
[ -x "$BIN" ] || { echo "no $BIN: run Scripts/build_matched.sh first"; exit 1; }
rm -rf "$APP" "$OUT/$NAME.zip"; mkdir -p "$C/MacOS" "$C/Frameworks" "$C/Resources"
cp "$BIN" "$C/MacOS/aoe_native"; strip -S "$C/MacOS/aoe_native"

# every library that is not part of macOS goes into the app, and theirs too
bundle() {
  otool -L "$1" | tail -n +2 | awk '{print $1}' | grep -vE '^(/usr/lib|/System|@)' | while read -r lib; do
    n=$(basename "$lib")
    if [ "$n" != "$(basename "$1")" ]; then
      if [ ! -f "$C/Frameworks/$n" ]; then
        cp -L "$lib" "$C/Frameworks/$n"; chmod u+w "$C/Frameworks/$n"
        install_name_tool -id "@rpath/$n" "$C/Frameworks/$n" 2>/dev/null
        bundle "$C/Frameworks/$n"
      fi
      install_name_tool -change "$lib" "@rpath/$n" "$1" 2>/dev/null
    fi
  done
}
bundle "$C/MacOS/aoe_native"
otool -l "$C/MacOS/aoe_native" | awk '/LC_RPATH/{p=1} p&&/path /{print $2; p=0}' | while read -r p; do install_name_tool -delete_rpath "$p" "$C/MacOS/aoe_native" 2>/dev/null; done
install_name_tool -add_rpath "@executable_path/../Frameworks" "$C/MacOS/aoe_native" 2>/dev/null
MIN=$(for f in "$C/MacOS/aoe_native" "$C/Frameworks/"*; do otool -l "$f" | awk '/minos/{print $2}'; done | sort -V | tail -1)

cat > "$C/Info.plist" <<P
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict>
  <key>CFBundleName</key><string>$NAME</string>
  <key>CFBundleDisplayName</key><string>$NAME</string>
  <key>CFBundleIdentifier</key><string>local.aoe2-native</string>
  <key>CFBundleExecutable</key><string>aoe_native</string>
  <key>CFBundlePackageType</key><string>APPL</string>
  <key>CFBundleShortVersionString</key><string>0.1</string>
  <key>CFBundleVersion</key><string>$(git -C "$R" rev-list --count HEAD)</string>
  <key>LSMinimumSystemVersion</key><string>$MIN</string>
  <key>LSApplicationCategoryType</key><string>public.app-category.strategy-games</string>
  <key>NSHighResolutionCapable</key><true/>
  <key>NSLocalNetworkUsageDescription</key><string>Multiplayer looks for games on your network and connects to the other players' computers.</string>
</dict></plist>
P
for f in "$C/Frameworks/"*; do codesign -f -s - "$f" 2>/dev/null; done
codesign -f -s - "$APP" 2>/dev/null; codesign --verify --deep --strict "$APP"
if find "$APP" | grep -iE '\.(drs|dat|exe|slp|cpn|scn|mp3|wav)$'; then echo "game files in the app"; exit 1; fi
if otool -L "$C/MacOS/aoe_native" "$C/Frameworks/"* | grep -v ':$' | grep -E '/opt/|/usr/local'; then echo "library outside the app"; exit 1; fi
ditto -c -k --keepParent "$APP" "$OUT/$NAME.zip"
echo "$APP ($(du -sh "$APP" | cut -f1), $(lipo -archs "$C/MacOS/aoe_native"), macOS $MIN or later)"
echo "$OUT/$NAME.zip"
