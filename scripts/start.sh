#!/usr/bin/env bash
set -euo pipefail

cleanup() {
  local exit_code=$?
  if [[ $exit_code -ne 0 ]]; then
    echo "[ERROR] start.sh failed with exit code $exit_code" >&2
  fi
}
trap cleanup EXIT

if [[ ! -f .env ]]; then
  cp .env.example .env
  echo "[INFO] Created .env from .env.example"
fi

set -a
# shellcheck source=/dev/null
source .env
set +a

NETWORK_NAME="sis-network"
VOLUME_NAME="sis_pg_data"
DB_CONTAINER="sis-postgres"
APP_CONTAINER="sis-app"
APP_IMAGE="${DOCKER_HUB_USER:-simgeulusan}/${IMAGE_NAME:-sis-project-app}:${IMAGE_TAG:-v1.0}"

if ! docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
  docker network create "$NETWORK_NAME" >/dev/null
  echo "[INFO] Created network: $NETWORK_NAME"
else
  echo "[INFO] Network already exists: $NETWORK_NAME"
fi

if ! docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
  docker volume create "$VOLUME_NAME" >/dev/null
  echo "[INFO] Created volume: $VOLUME_NAME"
else
  echo "[INFO] Volume already exists: $VOLUME_NAME"
fi

if docker ps -a --format '{{.Names}}' | grep -qx "$DB_CONTAINER"; then
  if ! docker ps --format '{{.Names}}' | grep -qx "$DB_CONTAINER"; then
    docker start "$DB_CONTAINER" >/dev/null
    echo "[INFO] Started existing container: $DB_CONTAINER"
  else
    echo "[INFO] Container already running: $DB_CONTAINER"
  fi
else
  docker run -d \
    --name "$DB_CONTAINER" \
    --network "$NETWORK_NAME" \
    -e POSTGRES_DB="$POSTGRES_DB" \
    -e POSTGRES_USER="$POSTGRES_USER" \
    -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
    -e PGDATA=/var/lib/postgresql/data \
    -v "$VOLUME_NAME:/var/lib/postgresql/data" \
    postgres:latest >/dev/null
  echo "[INFO] Created and started container: $DB_CONTAINER"
fi

echo "[INFO] Waiting for PostgreSQL to be ready..."
retries=30
until docker exec "$DB_CONTAINER" pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; do
  retries=$((retries - 1))
  if [[ $retries -le 0 ]]; then
    echo "[ERROR] PostgreSQL did not become ready in time." >&2
    exit 1
  fi
  sleep 1
done
echo "[INFO] PostgreSQL is ready."

echo "[INFO] Building application image: $APP_IMAGE"
docker build -t "$APP_IMAGE" .

if docker ps -a --format '{{.Names}}' | grep -qx "$APP_CONTAINER"; then
  docker rm -f "$APP_CONTAINER" >/dev/null
fi

docker run -d \
  --name "$APP_CONTAINER" \
  --network "$NETWORK_NAME" \
  --env-file .env \
  "$APP_IMAGE" \
  sleep infinity >/dev/null

echo "[INFO] System started successfully."
