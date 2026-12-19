#!/usr/bin/env bash
# Flash ASUS stock V322 to the X20 controller only when it sits in its ITE loader (048d:89dc).
# Refuses to run otherwise, so a running or absent controller is never touched.
set -euo pipefail
ssh -o BatchMode=yes x20 'bash -s' <<'REMOTE'
set -euo pipefail
cd ~/x20-fwupd-build
STOCK=FGA80101.RC74XA.322.bin
echo "384dd9654da1ebb5f816daba2c14aab2cfd122d787be2e4fe10d193da36ace12  $STOCK" | sha256sum -c -
lsusb -d 048d:89dc >/dev/null || { echo "controller is not in loader mode, nothing flashed"; exit 1; }
I=$PWD/inst
F="sudo -n env LD_LIBRARY_PATH=$I/lib:$I/lib64 $I/bin/fwupdtool --plugins asus_hid --no-safety-check"
BL=$($F get-devices --json 2>/dev/null | python3 -I -c "import json,sys;t=sys.stdin.read();d=json.loads(t[t.find('{'):]);print([x['DeviceId'] for x in d['Devices'] if 'is-bootloader' in x.get('Flags',[])][0])")
echo "loader device $BL"
timeout 600 $F --allow-reinstall --force install-blob "$STOCK" "$BL" 2>&1 | tail -5 || true
sleep 25
lsusb | grep -iE "0b05:1b4c|048d:89dc" || echo "controller absent after flash"
REMOTE
