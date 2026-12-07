#!/bin/bash
set -euo pipefail
here=$(cd -- "$(dirname -- "$0")" && pwd)
fw=${OVMF_DIR:-/usr/share/OVMF}
qemu=${QEMU:-qemu-system-x86_64}
mode=${1:-direct}
test "$mode" = direct || test "$mode" = refind
work=$(mktemp -d)
job=
trap 'if [ -n "$job" ]; then kill "$job" 2>/dev/null || :; wait "$job" 2>/dev/null || :; fi; rm -rf -- "$work"' EXIT
mkdir -p "$work/esp/EFI/BOOT" "$work/esp/EFI/XALL"
cp "$fw/OVMF_VARS_4M.fd" "$work/vars.fd"
if [ "$mode" = direct ]; then
    cp "$here/build/bootxall.efi" "$work/esp/EFI/BOOT/BOOTX64.EFI"
else
    cp "${REFIND_EFI:-/usr/share/refind/refind/refind_x64.efi}" "$work/esp/EFI/BOOT/BOOTX64.EFI"
    cp "$here/build/bootxall.efi" "$work/esp/EFI/XALL/bootxall.efi"
    cat > "$work/esp/EFI/BOOT/refind.conf" <<'CFG'
timeout 1
textonly
scanfor manual
default_selection "XALL prototype"
menuentry "XALL prototype" {
    loader /EFI/XALL/bootxall.efi
}
CFG
fi
"$qemu" -machine q35,accel=tcg -m 256 -display none -serial stdio -monitor none \
  -net none -no-reboot \
  -drive "if=pflash,unit=0,format=raw,readonly=on,file=$fw/OVMF_CODE_4M.fd" \
  -drive "if=pflash,unit=1,format=raw,file=$work/vars.fd" \
  -drive "if=virtio,format=raw,readonly=on,file=fat:ro:$work/esp" > "$work/console.log" 2>&1 &
job=$!
for i in $(seq 1 36); do
    if grep -Fq 'XALL: retour au menu.' "$work/console.log"; then break; fi
    if ! kill -0 "$job" 2>/dev/null; then break; fi
    sleep 1
done
# Strip cursor/colour escapes from the serial transcript.
python3 - "$work/console.log" <<'PY'
import re, sys
from pathlib import Path
text = Path(sys.argv[1]).read_text(errors="replace")
print(re.sub(r'\x1b\[[0-?]*[ -/]*[@-~]', '', text), end='')
PY
grep -Fq 'XALL EFI prototype v0: executing the embedded guest' "$work/console.log"
grep -Fq 'XALL: BOOT OK [17 bits]' "$work/console.log"
grep -Fq 'XALL: BOOT OK [257 bits]' "$work/console.log"
