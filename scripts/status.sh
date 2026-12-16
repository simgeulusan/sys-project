#!/usr/bin/env bash
set -euo pipefail

cleanup() {
  local exit_code=$?
  if [[ $exit_code -ne 0 ]]; then
    echo "[ERROR] status.sh failed with exit code $exit_code" >&2
  fi
}
trap cleanup EXIT

echo "=== Containers ==="
docker ps -a --filter "name=sis-" --format "table {{.Names}}\t{{.Status}}\t{{.Image}}"

echo ""
echo "=== Network ==="
docker network ls --filter "name=sis-network"

echo ""
echo "=== Volume ==="
docker volume ls --filter "name=sis_pg_data"
