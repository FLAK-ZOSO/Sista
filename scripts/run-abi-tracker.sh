#!/bin/sh
# Build every library version listed in the ABI Tracker profile.
set -eu
repo=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
work=${1:-/tmp/sista-abi-analysis-og}
mkdir -p "$work"
work=$(CDPATH= cd -- "$work" && pwd)
profile="$repo/scripts/abi-tracker.json"

# Derive build inputs from the ABI Tracker profile.
manifest="$work/versions.tsv"
python3 "$repo/scripts/abi_tracker_manifest.py" "$profile" "$manifest"

while IFS="$(printf '\t')" read -r version install ref; do
    case "$install" in
        /*) install_dir=$install ;;
        *) install_dir="$work/$install" ;;
    esac
    src="$work/src/$version"
    mkdir -p "$src" "$install_dir/lib" "$install_dir/include"
    if ! git -C "$repo" rev-parse --verify "${ref}^{commit}" >/dev/null 2>&1; then
        echo "Source ref '$ref' for ABI Tracker version '$version' does not exist" >&2
        exit 1
    fi
    git -C "$repo" archive "$ref" | tar -x -C "$src"
    (
        cd "$src"
        files='ansi border coordinates cursor field pawn'
        objects=''
        for file in $files; do
            g++ -std=c++17 -g -Og -fPIC -Iinclude -c "include/sista/$file.cpp" -o "$file.o"
            objects="$objects $file.o"
        done
        g++ -shared -Wl,-soname,libSista.so.3 -o "$install_dir/lib/libSista.so.$version" $objects
        g++ -std=c++17 -g -Og -fPIC -Iinclude -c include/sista/api.cpp -o api.o
        g++ -shared -Wl,-soname,libSista_api.so.3 -o "$install_dir/lib/libSista_api.so.$version" api.o "$install_dir/lib/libSista.so.$version"
        mkdir -p "$install_dir/include/sista"
        cp -R include/sista/. "$install_dir/include/sista/"
    )
done < "$manifest"

cd "$work"
# ABI Dumper 1.4 still requests the OldC++ parser, removed in newer
# Universal Ctags. Use a local copy with the supported C++ parser only.
if ! ctags --list-languages | grep -Fxq 'OldC++'; then
    dumper=$(command -v abi-dumper)
    mkdir -p "$work/tools"
    if ! grep -Fq '@Langs = ("C++", "OldC++");' "$dumper"; then
        echo "Unsupported abi-dumper: cannot adapt its OldC++ parser selection" >&2
        exit 1
    fi
    sed 's/@Langs = ("C++", "OldC++");/@Langs = ("C++");/' "$dumper" > "$work/tools/abi-dumper"
    chmod +x "$work/tools/abi-dumper"
    PATH="$work/tools:$PATH"
    export PATH
fi
abi-tracker -rebuild -regen-dump "$profile"
printf '\nReport: %s/timeline/Sista/index.html\n' "$work"
