#!/bin/bash
set -euo pipefail
cd "$(dirname -- "$0")"
make all test
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
pkg=grub-efi-xall-prototype
version='0.1~proto2'
dir="$work/usr/lib/$pkg"
install -d "$work/DEBIAN" "$dir"
install -m0644 build/bootxall.efi "$dir/bootxall.efi"
install -m0644 build/kernel.xall "$dir/kernel.xall"
cat > "$work/DEBIAN/control" <<CONTROL
Package: $pkg
Version: $version
Architecture: xall
Maintainer: XALL local prototype <xall-rebuild@localhost>
Section: admin
Priority: optional
Description: Standalone XALL boot prototype with visible EFI diagnostics
 Contains the unsigned x86-64 EFI launcher and its XALL guest.
 The launcher displays results for ten seconds before returning.
 No dependencies, maintainer scripts, EFI writes, or boot order changes.
CONTROL
dpkg-deb --root-owner-group -Zzstd -z8 --build "$work" "../dist/$(printf '%s_%s_xall.deb' "$pkg" "$version")"
