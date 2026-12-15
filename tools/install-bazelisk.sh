#!/usr/bin/env bash
set -euo pipefail

VERSION="v1.27.0"
BASE_URL="https://github.com/bazelbuild/bazelisk/releases/download/${VERSION}"

case "$(uname -m)" in
  x86_64|amd64)
    ASSET="bazelisk-linux-amd64"
    ;;
  aarch64|arm64)
    ASSET="bazelisk-linux-arm64"
    ;;
  *)
    echo "Unsupported Linux architecture: $(uname -m)" >&2
    exit 1
    ;;
esac

if command -v apt-get >/dev/null 2>&1; then
  if [[ "${EUID}" -eq 0 ]]; then
    apt-get update
    apt-get install -y curl
  else
    sudo -A apt-get update
    sudo -A apt-get install -y curl
  fi
else
  echo "This installer requires apt-get." >&2
  exit 1
fi

INSTALL_DIR="${XDG_BIN_HOME:-$HOME/.local/bin}"
DESTINATION="${INSTALL_DIR}/bazelisk"
DOWNLOAD="$(mktemp)"

cleanup() {
  rm -f "${DOWNLOAD}"
}
trap cleanup EXIT

curl --fail --location --silent --show-error "${BASE_URL}/${ASSET}" --output "${DOWNLOAD}"
mkdir -p "${INSTALL_DIR}"
install -m 0755 "${DOWNLOAD}" "${DESTINATION}"

if [[ ":${PATH}:" != *":${INSTALL_DIR}:"* ]]; then
  echo "Add ${INSTALL_DIR} to PATH, for example:"
  echo "  export PATH=\"${INSTALL_DIR}:\$PATH\""
fi

echo "Installed Bazelisk ${VERSION} at ${DESTINATION}"
