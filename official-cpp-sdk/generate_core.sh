#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SPECS_DIR="${ROOT_DIR}/../official-specs"
GSOAP_DIR="${ROOT_DIR}/../gsoap-src/gsoap"
WSDL_DIR="${ROOT_DIR}/wsdl-local"
GEN_DIR="${ROOT_DIR}/generated"

WSDL2H="${GSOAP_DIR}/bin/linux386/wsdl2h"
SOAPCPP2="${GSOAP_DIR}/bin/linux386/soapcpp2"
TYPEMAP="${GSOAP_DIR}/wsdl/typemap.dat"

for path in "$SPECS_DIR" "$GSOAP_DIR" "$WSDL2H" "$SOAPCPP2" "$TYPEMAP"; do
    if [[ ! -e "$path" ]]; then
        echo "Missing dependency: $path" >&2
        exit 1
    fi
done

fetch() {
    local url="$1"
    local out="$2"
    curl -L --max-time 30 -o "$out" "$url"
}

rm -rf "$WSDL_DIR" "$GEN_DIR" "${ROOT_DIR}/onvif_core.h"
cp -a "${SPECS_DIR}/wsdl" "$WSDL_DIR"

fetch "http://docs.oasis-open.org/wsn/b-2.xsd" \
    "${WSDL_DIR}/ver10/schema/b-2.xsd"
fetch "https://www.w3.org/2005/05/xmlmime" \
    "${WSDL_DIR}/ver10/schema/xmlmime.xsd"
fetch "https://www.w3.org/2003/05/soap-envelope/" \
    "${WSDL_DIR}/ver10/schema/soap-envelope.xsd"
fetch "https://www.w3.org/2004/08/xop/include" \
    "${WSDL_DIR}/ver10/schema/xop-include.xsd"
fetch "https://www.w3.org/2001/xml.xsd" \
    "${WSDL_DIR}/ver10/schema/xml.xsd"

fetch "http://docs.oasis-open.org/wsrf/rw-2.wsdl" \
    "${WSDL_DIR}/ver10/events/wsdl/rw-2.wsdl"
fetch "http://docs.oasis-open.org/wsn/t-1.xsd" \
    "${WSDL_DIR}/ver10/events/wsdl/t-1.xsd"
fetch "http://docs.oasis-open.org/wsn/b-2.xsd" \
    "${WSDL_DIR}/ver10/events/wsdl/b-2.xsd"
fetch "https://www.w3.org/2005/08/addressing/ws-addr.xsd" \
    "${WSDL_DIR}/ver10/events/wsdl/ws-addr.xsd"
fetch "http://docs.oasis-open.org/wsrf/r-2.xsd" \
    "${WSDL_DIR}/ver10/events/wsdl/r-2.xsd"
fetch "http://docs.oasis-open.org/wsrf/bf-2.xsd" \
    "${WSDL_DIR}/ver10/events/wsdl/bf-2.xsd"

cp "${WSDL_DIR}/ver10/events/wsdl/ws-addr.xsd" "${WSDL_DIR}/ver10/schema/ws-addr.xsd"
cp "${WSDL_DIR}/ver10/events/wsdl/t-1.xsd" "${WSDL_DIR}/ver10/schema/t-1.xsd"
cp "${WSDL_DIR}/ver10/events/wsdl/b-2.xsd" "${WSDL_DIR}/ver10/schema/b-2.xsd"
cp "${WSDL_DIR}/ver10/events/wsdl/bf-2.xsd" "${WSDL_DIR}/ver10/schema/bf-2.xsd"
cp "${WSDL_DIR}/ver10/events/wsdl/r-2.xsd" "${WSDL_DIR}/ver10/schema/r-2.xsd"
cp "${WSDL_DIR}/ver10/schema/xml.xsd" "${WSDL_DIR}/ver10/events/wsdl/xml.xsd"

perl -0pi -e 's#location="http://docs\.oasis-open\.org/wsrf/rw-2\.wsdl"#location="rw-2.wsdl"#g;
    s#schemaLocation="http://www\.w3\.org/2005/08/addressing/ws-addr\.xsd"#schemaLocation="ws-addr.xsd"#g;
    s#schemaLocation="http://docs\.oasis-open\.org/wsn/t-1\.xsd"#schemaLocation="t-1.xsd"#g;
    s#schemaLocation="http://docs\.oasis-open\.org/wsn/b-2\.xsd"#schemaLocation="b-2.xsd"#g' \
    "${WSDL_DIR}/ver10/events/wsdl/event-vs.wsdl" \
    "${WSDL_DIR}/ver10/events/wsdl/event.wsdl"

perl -0pi -e 's#location="http://docs\.oasis-open\.org/wsrf/rw-2\.wsdl"#location="rw-2.wsdl"#g;
    s#schemaLocation="http://docs\.oasis-open\.org/wsn/b-2\.xsd"#schemaLocation="b-2.xsd"#g' \
    "${WSDL_DIR}/ver10/events/wsdl/bw-2-vs-mod.wsdl"

perl -0pi -e 's#schemaLocation="http://docs\.oasis-open\.org/wsrf/r-2\.xsd"#schemaLocation="r-2.xsd"#g' \
    "${WSDL_DIR}/ver10/events/wsdl/rw-2.wsdl"

perl -0pi -e 's#schemaLocation="http://docs\.oasis-open\.org/wsrf/bf-2\.xsd"#schemaLocation="bf-2.xsd"#g' \
    "${WSDL_DIR}/ver10/events/wsdl/r-2.xsd" \
    "${WSDL_DIR}/ver10/schema/r-2.xsd"

perl -0pi -e 's#schemaLocation="http://www\.w3\.org/2005/08/addressing/ws-addr\.xsd"#schemaLocation="ws-addr.xsd"#g;
    s#schemaLocation="http://docs\.oasis-open\.org/wsrf/bf-2\.xsd"#schemaLocation="bf-2.xsd"#g;
    s#schemaLocation="http://docs\.oasis-open\.org/wsn/t-1\.xsd"#schemaLocation="t-1.xsd"#g' \
    "${WSDL_DIR}/ver10/events/wsdl/b-2.xsd" \
    "${WSDL_DIR}/ver10/schema/b-2.xsd"

perl -0pi -e 's#schemaLocation="http://www\.w3\.org/2005/08/addressing/ws-addr\.xsd"#schemaLocation="ws-addr.xsd"#g;
    s#schemaLocation="http://www\.w3\.org/2001/xml\.xsd"#schemaLocation="xml.xsd"#g' \
    "${WSDL_DIR}/ver10/events/wsdl/bf-2.xsd" \
    "${WSDL_DIR}/ver10/schema/bf-2.xsd"

perl -0pi -e 's#schemaLocation="https://www\.w3\.org/2005/05/xmlmime"#schemaLocation="xmlmime.xsd"#g;
    s#schemaLocation="https://www\.w3\.org/2003/05/soap-envelope"#schemaLocation="soap-envelope.xsd"#g;
    s#schemaLocation="http://docs\.oasis-open\.org/wsn/b-2\.xsd"#schemaLocation="b-2.xsd"#g;
    s#schemaLocation="https://www\.w3\.org/2004/08/xop/include"#schemaLocation="xop-include.xsd"#g' \
    "${WSDL_DIR}/ver10/schema/onvif.xsd"

perl -0pi -e 's#schemaLocation="http://www\.w3\.org/2001/xml\.xsd"#schemaLocation="xml.xsd"#g' \
    "${WSDL_DIR}/ver10/schema/soap-envelope.xsd"

"$WSDL2H" -d -P -t "$TYPEMAP" -o "${ROOT_DIR}/onvif_core.h" \
    "${WSDL_DIR}/ver10/device/wsdl/devicemgmt.wsdl" \
    "${WSDL_DIR}/ver10/media/wsdl/media.wsdl" \
    "${WSDL_DIR}/ver20/media/wsdl/media.wsdl" \
    "${WSDL_DIR}/ver20/imaging/wsdl/imaging.wsdl" \
    "${WSDL_DIR}/ver20/ptz/wsdl/ptz.wsdl"

mkdir -p "$GEN_DIR"
"$SOAPCPP2" -2 -C -j -L -x -n -d "$GEN_DIR" \
    -I "${GSOAP_DIR}:${GSOAP_DIR}/import:." \
    "${ROOT_DIR}/onvif_core.h"

echo "Generated core ONVIF C++ sources in ${GEN_DIR}"
