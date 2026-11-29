ROOT=$(cd "$(dirname "$0")/.."; pwd)

# Resave jucer files
"$ROOT/build/bin/JUCE/Projucer.app/Contents/MacOS/Projucer" --resave "$ROOT/rdpiano_juce.jucer"

cd "$ROOT/Builds/MacOSX"
# The macOS 15+ SDKs need a newer deployment target than JUCE 8.0.1 defaults to
xcodebuild -configuration Release MACOSX_DEPLOYMENT_TARGET="${MACOSX_DEPLOYMENT_TARGET:-12.0}" || exit 1
