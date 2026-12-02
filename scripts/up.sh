#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"
NETWORK_NAME="hospital_net"

cd "$PROJECT_DIR"

if command -v xhost >/dev/null 2>&1; then
    xhost +local:root >/dev/null
    trap 'xhost -local:root >/dev/null 2>&1 || true' EXIT
fi

if ! docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    docker network create "$NETWORK_NAME" >/dev/null
fi

if docker inspect my-postgres >/dev/null 2>&1; then
    echo "Используется существующий контейнер my-postgres."
    docker start my-postgres >/dev/null 2>&1 || true
    "$PROJECT_DIR/scripts/init_db.sh"
    docker network connect "$NETWORK_NAME" my-postgres >/dev/null 2>&1 || true

    docker compose build app
    docker compose run --rm --no-deps app
else
    echo "Контейнер my-postgres не найден, создаю базу и приложение через docker compose."
    docker compose up --build
fi
