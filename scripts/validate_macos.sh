#!/usr/bin/env bash
set -euo pipefail

if [[ $# -ne 2 ]]; then
  echo "Uso: $0 CONTACT_SOURCE EVIDENCE_DIR" >&2
  exit 2
fi
CONTACT_SOURCE="$1"
EVIDENCE="$2"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
[[ -f "$ROOT/CMakeLists.txt" ]] || { echo "Fuente Contact no encontrada: $ROOT" >&2; exit 2; }
[[ "$CONTACT_SOURCE" == "$ROOT" ]] || { echo "CONTACT_SOURCE debe apuntar a $ROOT" >&2; exit 2; }
[[ ! -e "$EVIDENCE" ]] || { echo "La carpeta de evidencia ya existe; no se modificó: $EVIDENCE" >&2; exit 2; }

mkdir -p "$EVIDENCE"
printf 'Contact source: %s\nEvidence: %s\n' "$ROOT" "$EVIDENCE" | tee "$EVIDENCE/environment.log"
sw_vers -productVersion 2>&1 | tee -a "$EVIDENCE/environment.log"
clang --version 2>&1 | head -n 1 | tee -a "$EVIDENCE/environment.log"
cmake --version 2>&1 | head -n 1 | tee -a "$EVIDENCE/environment.log"

set -o pipefail
cmake -S "$ROOT" -B "$EVIDENCE/contact-build-release" \
  -DCMAKE_BUILD_TYPE=Release -DCONTACT_BUILD_TESTS=ON \
  2>&1 | tee "$EVIDENCE/contact-configure-release.log"
cmake --build "$EVIDENCE/contact-build-release" --parallel 4 \
  2>&1 | tee "$EVIDENCE/contact-build-release.log"
ctest --test-dir "$EVIDENCE/contact-build-release" --output-on-failure \
  2>&1 | tee "$EVIDENCE/contact-ctest-release.log"

cmake -S "$ROOT" -B "$EVIDENCE/contact-build-sanitize" \
  -DCMAKE_BUILD_TYPE=Debug -DCONTACT_ENABLE_SANITIZERS=ON \
  -DCONTACT_BUILD_TESTS=ON \
  2>&1 | tee "$EVIDENCE/contact-configure-sanitize.log"
cmake --build "$EVIDENCE/contact-build-sanitize" --parallel 4 \
  2>&1 | tee "$EVIDENCE/contact-build-sanitize.log"
ctest --test-dir "$EVIDENCE/contact-build-sanitize" --output-on-failure \
  2>&1 | tee "$EVIDENCE/contact-ctest-sanitize.log"

CONTACT_PREFIX="$EVIDENCE/contact-install"
cmake --install "$EVIDENCE/contact-build-release" --prefix "$CONTACT_PREFIX" \
  2>&1 | tee "$EVIDENCE/contact-install.log"
CONSUMER_BUILD="$EVIDENCE/consumer-build"
cmake -S "$ROOT/examples/installed_consumer" -B "$CONSUMER_BUILD" \
  -DCMAKE_PREFIX_PATH="$CONTACT_PREFIX" -DCMAKE_BUILD_TYPE=Release \
  2>&1 | tee "$EVIDENCE/consumer-configure.log"
cmake --build "$CONSUMER_BUILD" --parallel 4 \
  2>&1 | tee "$EVIDENCE/consumer-build.log"
DYLD_LIBRARY_PATH="$CONTACT_PREFIX/lib${DYLD_LIBRARY_PATH:+:$DYLD_LIBRARY_PATH}" \
  "$CONSUMER_BUILD/contact_external_consumer" \
  2>&1 | tee "$EVIDENCE/consumer-run.log"

nm -gU "$CONTACT_PREFIX/lib/libvmar_contact.dylib" 2>&1 \
  | grep '_vmar_contact_' | tee "$EVIDENCE/public-symbols.txt"
otool -L "$CONTACT_PREFIX/lib/libvmar_contact.dylib" \
  2>&1 | tee "$EVIDENCE/contact-otool.txt"
printf 'CONTACT-H01 native macOS gates PASS\n' | tee "$EVIDENCE/native-gates-result.txt"
