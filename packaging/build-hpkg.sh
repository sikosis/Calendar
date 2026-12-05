#!/bin/sh

set -eu

publish=false
if [ "$#" -eq 1 ] && [ "$1" = "--publish" ]; then
	publish=true
elif [ "$#" -ne 0 ]; then
	echo "Usage: $0 [--publish]" >&2
	exit 2
fi

version="0.9.0"
revision="2"
scriptDirectory="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"
sourceDirectory="$(CDPATH= cd -- "$scriptDirectory/.." && pwd)"
outputDirectory="$sourceDirectory/packages"

for commandName in getarch make package sed; do
	if ! command -v "$commandName" >/dev/null 2>&1; then
		echo "Required command not found: $commandName" >&2
		exit 1
	fi
done

architecture="$(getarch)"
case "$architecture" in
	x86_64)
		haikuRequirement="haiku"
		;;
	x86)
		haikuRequirement="haiku_x86"
		;;
	x86_gcc2)
		echo "The GCC 2 build is not supported. Run this with setarch x86." >&2
		exit 1
		;;
	*)
		echo "Unsupported Haiku architecture: $architecture" >&2
		exit 1
		;;
esac

packageName="hcalendar-$version-$revision-$architecture.hpkg"
outputFile="$outputDirectory/$packageName"
if [ -e "$outputFile" ]; then
	echo "Refusing to overwrite existing package: $outputFile" >&2
	exit 1
fi

echo "Running portable tests..."
make -C "$sourceDirectory/tests" test

echo "Checking the Calendar build..."
make -C "$sourceDirectory" default
# Skip dependency-file generation when querying the binary path.
buildTarget="$(make -s --no-print-directory -C "$sourceDirectory" DEPENDS= print-build-target)"
case "$buildTarget" in
	/*) ;;
	*) buildTarget="$sourceDirectory/$buildTarget" ;;
esac
make -C "$sourceDirectory" catkeys

stageDirectory="$(mktemp -d "${TMPDIR:-/tmp}/calendar-package.XXXXXXXX")"
trap 'rm -rf "$stageDirectory"' EXIT HUP INT TERM

mkdir -p "$stageDirectory/apps"
mkdir -p "$stageDirectory/data/deskbar/menu/Applications"
mkdir -p "$stageDirectory/documentation/packages/hcalendar"

cp "$buildTarget" "$stageDirectory/apps/Calendar"
make -C "$sourceDirectory" bindcatalogs TARGET="$stageDirectory/apps/Calendar"
cp -R "$sourceDirectory/documentation/." \
	"$stageDirectory/documentation/packages/hcalendar"
cp "$sourceDirectory/LICENSE" \
	"$stageDirectory/documentation/packages/hcalendar/LICENSE"
cp "$sourceDirectory/README.md" \
	"$stageDirectory/documentation/packages/hcalendar/README.md"
ln -s ../../../../apps/Calendar \
	"$stageDirectory/data/deskbar/menu/Applications/Calendar"

sed \
	-e "s|@VERSION@|$version|g" \
	-e "s|@REVISION@|$revision|g" \
	-e "s|@ARCHITECTURE@|$architecture|g" \
	-e "s|@HAIKU_REQUIREMENT@|$haikuRequirement|g" \
	"$scriptDirectory/PackageInfo.in" > "$stageDirectory/.PackageInfo"

mkdir -p "$outputDirectory"
package create -C "$stageDirectory" "$outputFile"

echo "Created $outputFile"

if [ "$publish" = true ]; then
	if command -v umami >/dev/null 2>&1; then
		umami publish "$outputFile"
	else
		echo "Skipping publication because umami was not found in PATH."
	fi
fi
