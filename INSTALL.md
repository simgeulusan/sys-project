# Installation Guide

## Prerequisites
- Docker Engine / Docker Desktop
- Bash and shellcheck
- Git

## Setup Steps
1. Clone: `git clone https://github.com/simgeulusan/sys-project.git && cd sys-project`
2. Optional env setup: `cp .env.example .env`
3. Start containers: `./scripts/start.sh`

## Management Scripts
- `./scripts/start.sh`: Creates network/volume, starts PostgreSQL, waits with `pg_isready`, builds and starts `sis-app`.
- `./scripts/stop.sh`: Stops and removes containers and network (preserves DB volume).
- `./scripts/reset.sh`: Removes containers, network, and persistent volume.
- `./scripts/status.sh`: Shows container, network, and volume status.
- `./scripts/push.sh`: Builds, tags, and pushes image to Docker Hub.
