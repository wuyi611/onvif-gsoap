#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
GSOAP_DIR="${ROOT_DIR}/../gsoap-src/gsoap"
SOAPCPP2="${GSOAP_DIR}/bin/linux386/soapcpp2"
OUT_DIR="${ROOT_DIR}/discovery-generated"

for path in "$GSOAP_DIR" "$SOAPCPP2" "${GSOAP_DIR}/import/wsdd10.h"; do
    if [[ ! -e "$path" ]]; then
        echo "缺少依赖: $path" >&2
        exit 1
    fi
done

rm -rf "$OUT_DIR"
mkdir -p "$OUT_DIR"

"$SOAPCPP2" \
    -j -x -n \
    -d "$OUT_DIR" \
    -I "${GSOAP_DIR}:${GSOAP_DIR}/import" \
    "${GSOAP_DIR}/import/wsdd10.h"

echo "已生成 WS-Discovery 代码: ${OUT_DIR}"
