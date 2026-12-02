#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"

if [[ -f "$PROJECT_DIR/.env" ]]; then
    set -a
    source "$PROJECT_DIR/.env"
    set +a
fi

CONTAINER="${DB_CONTAINER:-my-postgres}"
DB_NAME="${DB_NAME:-hospital}"
DB_USER="${DB_USER:-postgres}"

if ! docker inspect "$CONTAINER" >/dev/null 2>&1; then
    echo "Контейнер '$CONTAINER' не найден. Запустите его или создайте через docker compose." >&2
    exit 1
fi

docker start "$CONTAINER" >/dev/null 2>&1 || true

READY=0
for _ in $(seq 1 30); do
    if docker exec "$CONTAINER" pg_isready -U "$DB_USER" >/dev/null 2>&1; then
        READY=1
        break
    fi
    sleep 1
done

if [[ "$READY" -ne 1 ]]; then
    echo "PostgreSQL в контейнере '$CONTAINER' не стал готов за 30 секунд." >&2
    exit 1
fi

if ! docker exec "$CONTAINER" psql -U "$DB_USER" -tAc \
    "SELECT 1 FROM pg_database WHERE datname = '$DB_NAME'" | grep -q 1; then
    docker exec "$CONTAINER" createdb -U "$DB_USER" "$DB_NAME"
    echo "Создана база данных '$DB_NAME'."
fi

docker exec -i "$CONTAINER" psql -v ON_ERROR_STOP=1 -U "$DB_USER" -d "$DB_NAME" \
    < "$PROJECT_DIR/db/init.sql"

echo "Схема применена к базе '$DB_NAME'."
