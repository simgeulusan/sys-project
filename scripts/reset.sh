#!/usr/bin/env bash
set -euo pipefail

cleanup() {
  local exit_code=$?
  if [[ $exit_code -ne 0 ]]; then
    echo "[ERROR] reset.sh failed with exit code $exit_code" >&2
  fi
}
trap cleanup EXIT

"$(dirname "$0")/stop.sh"

if docker volume inspect sis_pg_data >/dev/null 2>&1; then
  docker volume rm sis_pg_data >/dev/null
  echo "[INFO] Removed volume: sis_pg_data"
else
  echo "[INFO] Volume not found: sis_pg_data"
fi
