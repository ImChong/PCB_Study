#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
name=${1:-Beacon}
case "$name" in
  Beacon|Vector) ;;
  *) echo 'Use Beacon or Vector' >&2; exit 2 ;;
esac
cd "$name"
if [ -e evidence ]; then
    bak=$(mktemp -d ./previous.XXXXXX)
    mv evidence "$bak"/
    echo "Previous reports saved to $bak"
fi
mkdir -p evidence/plots
kicad-cli version >evidence/tool-version.txt
kicad-cli sch erc --severity-error --exit-code-violations -o evidence/erc.txt "$name.kicad_sch"
kicad-cli pcb drc --refill-zones --schematic-parity --exit-code-violations -o evidence/drc.txt "$name.kicad_pcb"
layers=F.Cu,B.Cu,F.Paste,B.Paste,F.Silkscreen,B.Silkscreen,F.Mask,B.Mask,Edge.Cuts
if [ "$name" = Vector ]; then layers="$layers,In1.Cu,In2.Cu"; fi
kicad-cli pcb export gerbers -l "$layers" -o evidence/plots/ "$name.kicad_pcb"
kicad-cli pcb export drill -o evidence/plots/ "$name.kicad_pcb"
kicad-cli sch export bom --exclude-dnp -o evidence/bom.csv "$name.kicad_sch"
kicad-cli pcb export pos --format csv --units mm --exclude-dnp -o evidence/pos.csv "$name.kicad_pcb"
(sha256sum "$name.kicad_pro" "$name.kicad_sch" "$name.kicad_pcb" evidence/{drc,erc,tool-version}.txt evidence/*.csv evidence/plots/*) >evidence/SHA256SUMS
printf 'Reviewed by software only. Teaching example. Not for production.\n'
