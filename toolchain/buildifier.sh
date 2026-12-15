#!/usr/bin/env bash
set -euo pipefail

BUILDIFIER_ARG="$1"
MODE="$2"

if [[ -z "${RUNFILES_DIR:-}" && -n "${0:-}" ]]; then
  RUNFILES_DIR="${0}.runfiles"
fi

if [[ "${BUILDIFIER_ARG}" == /* ]]; then
  BUILDIFIER="${BUILDIFIER_ARG}"
elif [[ -n "${RUNFILES_DIR:-}" && -f "${RUNFILES_DIR}/${BUILDIFIER_ARG}" ]]; then
  BUILDIFIER="${RUNFILES_DIR}/${BUILDIFIER_ARG}"
elif [[ -f "${PWD}/${BUILDIFIER_ARG}" ]]; then
  BUILDIFIER="${PWD}/${BUILDIFIER_ARG}"
else
  echo "Could not locate Buildifier: ${BUILDIFIER_ARG}" >&2
  exit 1
fi

if [[ "${MODE}" == "fix" ]]; then
  BUILDER_MODE="fix"
else
  BUILDER_MODE="check"
fi

if [[ -n "${BUILD_WORKSPACE_DIRECTORY:-}" ]]; then
  WORKSPACE_DIR="${BUILD_WORKSPACE_DIRECTORY}"
elif [[ -n "${TEST_SRCDIR:-}" && -n "${TEST_WORKSPACE:-}" ]]; then
  WORKSPACE_DIR="${TEST_SRCDIR}/${TEST_WORKSPACE}"
else
  WORKSPACE_DIR="$(pwd)"
fi

"${BUILDIFIER}" "-mode=${BUILDER_MODE}" -r "${WORKSPACE_DIR}"
