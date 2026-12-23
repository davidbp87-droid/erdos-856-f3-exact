#!/bin/sh
# One-command reproduction: independent verifier + exact B&B certification N<=88.
set -e
cd "$(dirname "$0")"
python3 verify.py
gcc -O3 -o exact_bb exact_bb.c
python3 - <<'EOF'
import json, subprocess, re
tab = json.load(open('table88.json'))
for N in range(1, 89):
    S = set(tab[str(N)]['set'])
    deleted = [n for n in range(1, N+1) if n not in S] or [0]
    out = subprocess.run(['./exact_bb', str(N), ','.join(map(str, deleted))],
                         capture_output=True, text=True, check=True).stdout
    m = re.search(r'nodes=(\d+).* set=([\d,]+)', out)
    assert [int(x) for x in m.group(2).split(',')] == tab[str(N)]['set'], N
    print(f"N={N} certified optimal (nodes={m.group(1)})")
print("ALL N<=88 CERTIFIED EXACT")
EOF
