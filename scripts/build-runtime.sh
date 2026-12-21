#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p public/runtime
cp node_modules/v86/build/v86*.wasm public/runtime/
cp node_modules/v86/LICENSE public/runtime/V86-LICENSE.txt
# BIOS files are vendored with the project; retrieve only if absent.
for f in seabios.bin vgabios.bin; do
  test -s "public/runtime/$f" || curl --fail --retry 3 -L "https://raw.githubusercontent.com/copy/v86/3d290f2/bios/$f" -o "public/runtime/$f"
done
test -s public/runtime/kernel.bin && test -s public/runtime/rootfs.cpio.gz && exit 0
tmp=$(mktemp -d)
container=""
cleanup(){ if [[ -n "$container" ]]; then docker rm -f "$container" >/dev/null 2>&1 || true; fi; sudo rm -rf -- "$tmp"; }
trap cleanup EXIT
container=$(docker create --platform linux/386 alpine:3.22 sh -c 'apk add --no-cache linux-virt bash g++ python3 py3-pip make coreutils findutils grep sed util-linux procps nano && depmod -a "$(ls /lib/modules | head -n1)"')
docker start -a "$container"
mkdir "$tmp/root"
docker export "$container" | sudo tar -x -C "$tmp/root"
sudo python3 scripts/pack-root.py "$tmp/root" "$PWD/public/runtime"
sudo chown "$(id -u):$(id -g)" public/runtime/{kernel.bin,rootfs.cpio.gz}
