# Student Information System (SIS) with Docker Containers

A C++ CLI Student Information System backed by PostgreSQL, orchestrated with Bash scripts and Docker containers (without Docker Compose).

## Docker Hub Image
- Public Image: https://hub.docker.com/r/simgeulusan/sis-project-app
- Pull: `docker pull simgeulusan/sis-project-app:v1.0`

## Architecture
- `sis-postgres`: Official `postgres:latest` container with named volume `sis_pg_data` on `sis-network`.
- `sis-app`: Custom Ubuntu 24.04 C++17 container compiled with CMake and `libpqxx`.
- `scripts/`: Idempotent Bash scripts (`start.sh`, `stop.sh`, `reset.sh`, `status.sh`, `push.sh`).

## Quick Start
    ./scripts/start.sh
    ./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
    ./sis list
    ./sis update --id 1001 --email ali.yilmaz@school.edu
    ./sis delete --id 1001
    ./scripts/stop.sh

## Documentation
- INSTALL.md
- MANUAL.md
