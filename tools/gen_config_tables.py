#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Generate docs/plugins/*-config.md from the collected config.ini files."""
import configparser
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / 'docs' / 'plugins'

CONFIGS = {
    'auto-pickup': ROOT / 'plugins' / 'Auto-Pickup-Plugin' / 'config.ini',
    'commission-quick-claim': ROOT / 'plugins' / 'Commission-Quick-Claim' / 'config.ini',
    'gamepad-custom': ROOT / 'plugins' / 'Gamepad-Custom-Plugin' / 'config.ini',
    'main-ui-custom': ROOT / 'plugins' / 'Main-UI-Custom-Plugin' / 'config.ini',
    'skill-cd-display': ROOT / 'plugins' / 'Skill-CD-Display-Plugin' / 'config.ini',
    'fufuplugin-unlocker-island': ROOT / 'configs' / 'FufuLauncher-FuFuPlugin' / 'config.ini',
    'genshin-valhalla-main-plugin': ROOT / 'embedded' / 'Genshin-Valhalla' / 'GenshinValhalla' / 'Plugins' / 'Main' / 'config.ini',
}


def parse(path):
    cp = configparser.ConfigParser(interpolation=None, strict=False)
    cp.optionxform = str
    cp.read_string(path.read_text(encoding='utf-8-sig'))
    return cp


def esc(value):
    value = (value or '').replace('\r', '').replace('\n', '<br>')
    value = value.replace('|', '\\|').strip()
    return value or '—'


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    for slug, path in CONFIGS.items():
        cp = parse(path)
        rows = []
        for sec in cp.sections():
            if sec.lower() == 'general':
                continue
            d = cp[sec]
            name = d.get('Name', sec)
            typ = d.get('Type', '—')
            val = d.get('Value', '')
            desc = d.get('Description', '')
            if d.get('Options'):
                try:
                    opts = json.loads(d['Options'])
                    labels = ' / '.join(o.get('Label', str(o.get('Value'))) for o in opts)
                    desc = (desc + ' ' if desc else '') + f'可选值：{labels}。'
                except Exception:
                    pass
            if d.get('OptionsSource'):
                desc = (desc + ' ' if desc else '') + f'选项来源：{d["OptionsSource"]}。'
            rows.append((sec, esc(name), esc(typ), esc(val if val != '' else '（空）'), esc(desc)))
        lines = [
            f'<!-- 本表由 config.ini 生成：{path.relative_to(ROOT).as_posix()} -->',
            '',
            '| 配置节 | 显示名 | 类型 | 默认值 | 说明 |',
            '| --- | --- | --- | --- | --- |',
        ]
        lines += ['| ' + ' | '.join(row) + ' |' for row in rows]
        (OUT / f'{slug}-config.md').write_text('\n'.join(lines) + '\n', encoding='utf-8', newline='\n')
        print(f'{slug}: {len(rows)} rows')


if __name__ == '__main__':
    main()