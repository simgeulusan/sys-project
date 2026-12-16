#!/usr/bin/env bash
set -euo pipefail

cleanup() {
  local exit_code=$?
  if [[ $exit_code -ne 0 ]]; then
    echo "[ERROR] stop.sh failed with exit code $exit_code" >&2
  fi
}
trap cleanup EXIT

for container in sis-app sis-postgres; do
  if docker ps -a --format '{{.Names}}' | grep -qx "$container"; then
    docker rm -f "$container" >/dev/null
    echo "[INFO] Removed container: $container"
  else
    echo "[INFO] Container not found: $container"
  fi
done

if docker network inspect sis-network >/dev/null 2>&1; then
  docker network rm sis-network >/dev/null
  echo "[INFO] Removed network: sis-network"
else
  echo "[INFO] Network not found: sis-network"
fi
