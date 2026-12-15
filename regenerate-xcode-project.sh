#!/bin/bash

set -euo pipefail

project_root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
export PATH="/usr/local/bin:/usr/bin:/bin:/usr/sbin:/sbin:/opt/homebrew/bin:${PATH:-}"

if ! command -v cmake >/dev/null 2>&1; then
    printf '%s\n' "Error: CMake was not found. Install CMake 4.5 or newer and retry." >&2
    exit 1
fi

printf 'Regenerating the Xcode project in %s/build/xcode\n' "$project_root"
cmake -S "$project_root" -B "$project_root/build/xcode" -G Xcode
printf '%s\n' "Xcode project regeneration completed."
