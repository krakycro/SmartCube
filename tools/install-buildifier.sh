#!/usr/bin/env bash
set -euo pipefail

VERSION="v10.3.0"
BASE_URL="https://github.com/bazel-contrib/buildtools/releases/download/${VERSION}"

case "$(uname -m)" in
  x86_64|amd64)
    ASSET="buildifier-linux-amd64"
    EXPECTED_SHA256="5593d3228f4b1d81a43d6f9672dccd9c09bb760352e5c990250475f03f541e0a"
    ;;
  aarch64|arm64)
    ASSET="buildifier-linux-arm64"
    EXPECTED_SHA256="fd1aac1714bd0beb9a905b780151e305ec550f0acf2e039677015f06703dea25"
    ;;
  *)
    echo "Unsupported Linux architecture: $(uname -m)" >&2
    exit 1
    ;;
esac

INSTALL_DIR="${XDG_BIN_HOME:-$HOME/.local/bin}"
DESTINATION="${INSTALL_DIR}/buildifier"
DOWNLOAD="$(mktemp)"

cleanup() {
  rm -f "${DOWNLOAD}"
}
trap cleanup EXIT

curl --fail --location --silent --show-error "${BASE_URL}/${ASSET}" --output "${DOWNLOAD}"
ACTUAL_SHA256="$(sha256sum "${DOWNLOAD}" | awk '{ print $1 }')"
if [[ "${ACTUAL_SHA256}" != "${EXPECTED_SHA256}" ]]; then
  echo "Buildifier SHA-256 mismatch: expected ${EXPECTED_SHA256}, got ${ACTUAL_SHA256}" >&2
  exit 1
fi

mkdir -p "${INSTALL_DIR}"
install -m 0755 "${DOWNLOAD}" "${DESTINATION}"

if [[ ":${PATH}:" != *":${INSTALL_DIR}:"* ]]; then
  echo "Add ${INSTALL_DIR} to PATH, for example:"
  echo "  export PATH=\"${INSTALL_DIR}:\$PATH\""
fi

echo "Installed Buildifier ${VERSION} at ${DESTINATION}"
