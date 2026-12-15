#!/usr/bin/env bash
set -euo pipefail

if ! command -v apt-get >/dev/null 2>&1; then
  echo "This installer requires apt-get." >&2
  exit 1
fi

if [[ "${EUID}" -eq 0 ]]; then
  apt-get update
  apt-get install -y ca-certificates curl git unzip clang-format
else
  sudo -A apt-get update
  sudo -A apt-get install -y ca-certificates curl git unzip clang-format
fi

echo "Installed WSL build utilities: ca-certificates curl git unzip clang-format"
