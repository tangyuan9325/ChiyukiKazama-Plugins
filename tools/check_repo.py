#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Self-check for the collection repo: catalog, release hashes, links, and cleanliness."""
import hashlib
import json
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
errors = []
warnings = []


def sha256(path):
    h = hashlib.sha256()
    with path.open('rb') as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b''):
            h.update(chunk)
    return h.hexdigest()


def check(cond, msg):
    if not cond:
        errors.append(msg)


# 1. release checksums
sums_path = ROOT / 'releases' / 'SHA256SUMS.txt'
check(sums_path.is_file(), 'missing releases/SHA256SUMS.txt')
if sums_path.is_file():
    for line in sums_path.read_text(encoding='utf-8').splitlines():
        if not line.strip():
            continue
        parts = line.split('  ', 1)
        if len(parts) != 2:
            errors.append(f'bad SHA256SUMS line: {line!r}')
            continue
        expected, rel = parts
        p = ROOT / rel
        check(p.is_file(), f'missing release asset: {rel}')
        if p.is_file():
            actual = sha256(p)
            check(actual == expected, f'hash mismatch: {rel} (expected {expected}, got {actual})')

# 2. catalog checks
cat_path = ROOT / 'catalog.json'
check(cat_path.is_file(), 'missing catalog.json')
if cat_path.is_file():
    cat = json.loads(cat_path.read_text(encoding='utf-8'))
    for plugin in cat.get('plugins', []):
        for key in ('local_path', 'docs'):
            p = ROOT / plugin[key]
            check(p.exists(), f"catalog {plugin.get('id')}: missing {key} -> {plugin[key]}")
        cfg = plugin.get('config')
        if cfg:
            check((ROOT / cfg).is_file(), f"catalog {plugin.get('id')}: missing config -> {cfg}")
        rel = plugin.get('latest_release')
        if rel:
            p = ROOT / rel['path']
            check(p.is_file(), f"catalog {plugin.get('id')}: missing release -> {rel['path']}")
            if p.is_file():
                check(p.stat().st_size == rel['size'], f"catalog {plugin.get('id')}: size mismatch")
                check(sha256(p) == rel['sha256'], f"catalog {plugin.get('id')}: sha256 mismatch")
                digest = (rel.get('digest') or '').removeprefix('sha256:')
                if digest:
                    check(digest == rel['sha256'], f"catalog {plugin.get('id')}: digest != sha256")
    for ref in cat.get('reference_configs', []):
        check((ROOT / ref['path']).is_file(), f"missing reference config: {ref['path']}")

# 3. local markdown links
link_count = 0
for md in ROOT.rglob('*.md'):
    if any(part in ('.git',) for part in md.parts):
        continue
    text = md.read_text(encoding='utf-8-sig')
    for m in re.finditer(r'\[[^\]]*\]\(([^)#]+?)(?:#[^)]*)?\)', text):
        target = m.group(1).strip()
        if target.startswith(('http://', 'https://', 'mailto:', '#')):
            continue
        target = target.split(' ')[0]
        if not target:
            continue
        link_count += 1
        p = (md.parent / target).resolve()
        check(p.exists(), f'{md.relative_to(ROOT).as_posix()}: broken link -> {target}')

# 4. cleanliness / required files
for required in ('README.md', 'AGENTS.md', 'docs/excluded-repositories.md', 'releases/SHA256SUMS.txt'):
    check((ROOT / required).is_file(), f'missing required file: {required}')
check(not any((ROOT / 'plugins').rglob('.git')), 'found .git inside plugins/')
check(not any((ROOT / 'embedded').rglob('.git')), 'found .git inside embedded/')
bad_artifacts = [p for p in ROOT.rglob('*') if p.is_file() and p.suffix.lower() in ('.obj', '.tlog', '.recipe', '.lastbuildstate', '.pdb')]
check(not bad_artifacts, f'build artifacts found: {bad_artifacts[:5]}')

# 5. plugin source roots must exist
for name in ('Auto-Pickup-Plugin', 'Commission-Quick-Claim', 'Gamepad-Custom-Plugin', 'Main-UI-Custom-Plugin', 'Skill-CD-Display-Plugin', 'FufuLauncher.UnlockerIsland'):
    check((ROOT / 'plugins' / name).is_dir(), f'missing plugin source dir: plugins/{name}')
check((ROOT / 'embedded' / 'Genshin-Valhalla' / 'native' / 'MainPlugin' / 'MainPlugin.vcxproj').is_file(), 'missing embedded MainPlugin project')

if errors:
    print(f'FAIL: {len(errors)} error(s)')
    for e in errors:
        print('  -', e)
    sys.exit(1)
print(f'OK: {link_count} local links checked; {len(list(ROOT.rglob("*.md")))} markdown files; catalog and release hashes valid.')