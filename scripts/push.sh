#!/usr/bin/env bash
set -euo pipefail

cleanup() {
  local exit_code=$?
  if [[ $exit_code -ne 0 ]]; then
    echo "[ERROR] push.sh failed with exit code $exit_code" >&2
  fi
}
trap cleanup EXIT

if [[ ! -f .env ]]; then
  cp .env.example .env
fi

set -a
# shellcheck source=/dev/null
source .env
set +a

IMAGE_BASE="${DOCKER_HUB_USER:-simgeulusan}/${IMAGE_NAME:-sis-project-app}"
TAG="${IMAGE_TAG:-v1.0}"

echo "[INFO] Building and tagging image: $IMAGE_BASE:$TAG"
docker build -t "$IMAGE_BASE:$TAG" -t "$IMAGE_BASE:latest" .

echo "[INFO] Pushing to Docker Hub..."
docker push "$IMAGE_BASE:$TAG"
docker push "$IMAGE_BASE:latest"
echo "[INFO] Push completed."
