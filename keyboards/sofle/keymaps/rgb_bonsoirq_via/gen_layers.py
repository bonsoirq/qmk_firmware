#!/usr/bin/env python3
"""Generate an HTML visualisation of the Sofle keymap layers from keymap.c + keyboard.json."""
import html, json, re, sys

keymap_c, keyboard_json, out = sys.argv[1:4]
src = open(keymap_c).read()
geom = json.load(open(keyboard_json))['layouts']['LAYOUT']['layout']


def split_top(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur.strip()); cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def strip_comments(s):
    s = re.sub(r'/\*.*?\*/', '', s, flags=re.S)
    return re.sub(r'//[^\n]*', '', s)


km_block = strip_comments(src[src.index('keymaps[][MATRIX_ROWS]'):])
layers = []
for m in re.finditer(r'\[(_\w+)\]\s*=\s*LAYOUT\(', km_block):
    i, depth = m.end(), 1
    while depth:
        depth += {'(': 1, ')': -1}.get(km_block[i], 0); i += 1
    layers.append((m.group(1), split_top(km_block[m.end():i - 1])))
    if m.group(1) == '_ADJUST':
        break

enc = {}
enc_src = strip_comments(src[src.index('encoder_map'):])
for m in re.finditer(r'\[(_\w+)\]\s*=\s*\{(.*?)\}\s*,?\s*\n', enc_src):
    enc[m.group(1)] = re.findall(r'ENCODER_CCW_CW\(\s*(\w+(?:\(\w+\))?)\s*,\s*(\w+(?:\(\w+\))?)\s*\)', m.group(2))

layer_names = [n for n, _ in layers]
for n, keys in layers:
    assert len(keys) == len(geom), (n, len(keys))

LABELS = {
    'KC_ESC': 'Esc', 'KC_GRV': '`', 'KC_BSPC': '⌫ Bksp', 'KC_TAB': 'Tab', 'KC_LSFT': '⇧ Shift', 'KC_RSFT': '⇧ Shift',
    'KC_SCLN': ';', 'KC_QUOT': "'", 'KC_COMM': ',', 'KC_DOT': '.', 'KC_SLSH': '/', 'KC_MUTE': 'Mute',
    'KC_LCTL': 'Ctrl', 'KC_RCTL': 'Ctrl', 'KC_LGUI': 'Win', 'KC_LALT': 'Alt', 'KC_RALT': 'AltGr',
    'KC_SPC': 'Space', 'KC_ENT': 'Enter', 'TL_LOWR': 'LOWER', 'TL_UPPR': 'RAISE', 'MO(_ADJUST)': 'ADJUST',
    'KC_HOME': 'Home', 'KC_END': 'End', 'KC_PGUP': 'PgUp', 'KC_PGDN': 'PgDn',
    'C(KC_LEFT)': 'Word ←', 'C(KC_RGHT)': 'Word →',
    'KC_EXLM': '!', 'KC_AT': '@', 'KC_HASH': '#', 'KC_DLR': '$', 'KC_PERC': '%', 'KC_CIRC': '^', 'KC_AMPR': '&',
    'KC_ASTR': '*', 'KC_LPRN': '(', 'KC_RPRN': ')', 'KC_PIPE': '|', 'KC_EQL': '=', 'KC_MINS': '-', 'KC_PLUS': '+',
    'KC_LCBR': '{', 'KC_RCBR': '}', 'KC_LBRC': '[', 'KC_RBRC': ']', 'KC_UNDS': '_', 'KC_QUES': '?', 'KC_BSLS': '\\',
    'KC_INS': 'Ins', 'KC_PSCR': 'PrtSc', 'KC_APP': 'Menu', 'KC_MPRV': '⏮ Prev', 'KC_MPLY': '⏯ Play',
    'KC_MNXT': '⏭ Next', 'KC_CAPS': 'Caps', 'KC_LEFT': '←', 'KC_DOWN': '↓', 'KC_UP': '↑', 'KC_RGHT': '→',
    'KC_UNDO': 'Undo', 'KC_CUT': 'Cut', 'KC_COPY': 'Copy', 'KC_PASTE': 'Paste', 'KC_DEL': 'Del',
    'QK_BOOT': 'Boot­loader', 'QK_REBOOT': 'Reboot', 'EE_CLR': 'EEPROM clear', 'KC_NUM': 'NumLk',
    'KC_PDOT': 'Num .', 'UG_HUEU': 'Hue +', 'UG_HUED': 'Hue −', 'UG_TOGG': 'RGB on/off', 'UG_NEXT': 'RGB mode',
    'KC_VOLD': 'Vol −', 'KC_VOLU': 'Vol +', 'MS_WHLD': 'Scroll ↓', 'MS_WHLU': 'Scroll ↑',
    'UG_VALD': 'Bright −', 'UG_VALU': 'Bright +', 'UG_SATD': 'Sat −', 'UG_SATU': 'Sat +',
}
LAYER_INFO = {  # display name, LED colour, how to reach it
    '_QWERTY': ('QWERTY', '#DAA520', 'Base layer'),
    '_LOWER': ('LOWER', '#008080', 'Hold LOWER (left inner thumb)'),
    '_RAISE': ('RAISE', '#2f5bff', 'Hold RAISE (right inner thumb)'),
    '_ADJUST': ('ADJUST', '#8a2be2', 'Hold ADJUST (right outer thumb), or LOWER + RAISE together'),
}


def label(kc):
    if kc == 'XXXXXXX':
        return ''
    if kc in LABELS:
        return LABELS[kc]
    m = re.fullmatch(r'TO\((\d+)\)', kc)
    if m:
        return 'Lock ' + LAYER_INFO[layer_names[int(m.group(1))]][0]
    m = re.fullmatch(r'KC_P(\d)', kc)
    if m:
        return 'Num ' + m.group(1)
    if kc.startswith('KC_'):
        return kc[3:]
    return kc


def category(kc):
    if kc in ('QK_BOOT', 'QK_REBOOT', 'EE_CLR'):
        return 'danger'
    if kc.startswith(('RGB_', 'UG_')):
        return 'rgb'
    if kc.startswith(('TL_', 'MO(', 'TO(')):
        return 'layer'
    if kc in ('KC_LSFT', 'KC_RSFT', 'KC_LCTL', 'KC_RCTL', 'KC_LGUI', 'KC_LALT', 'KC_RALT'):
        return 'mod'
    if kc in ('KC_LEFT', 'KC_DOWN', 'KC_UP', 'KC_RGHT', 'KC_HOME', 'KC_END', 'KC_PGUP', 'KC_PGDN'):
        return 'nav'
    return ''


def knob_label(kc):
    # bare arrows on a knob read better as line movement
    return {'KC_UP': 'Line ↑', 'KC_DOWN': 'Line ↓'}.get(kc, label(kc))


U = 58  # px per key unit
W = max(k['x'] + k.get('w', 1) for k in geom) * U
H = max(k['y'] + k.get('h', 1) for k in geom) * U
ENC_IDX = [i for i, k in enumerate(geom) if k['matrix'] in ([4, 5], [9, 5])]  # encoder push buttons

base = layers[0][1]
sections = []
for li, (lname, keys) in enumerate(layers):
    name, colour, how = LAYER_INFO[lname]
    cells = []
    for i, (kc, g) in enumerate(zip(keys, geom)):
        style = f"left:{g['x'] * U}px;top:{g['y'] * U}px;width:{g.get('w', 1) * U - 6}px;height:{g.get('h', 1) * U - 6}px"
        cls = ['key']
        if kc == '_______':
            cls.append('trans'); text = label(base[i]) if li else ''
            title = 'Transparent: falls through to ' + label(base[i])
        elif kc == 'XXXXXXX':
            cls.append('none'); text = ''; title = 'Does nothing'
        else:
            cat = category(kc)
            if cat:
                cls.append(cat)
            text = label(kc); title = kc
            if cat == 'nav' and len(text) == 1:
                cls.append('big')
        if i in ENC_IDX:
            cls.append('enc')
            side = 0 if i == ENC_IDX[0] else 1
            ccw, cw = enc[lname][side]
            title += f' | knob: ⟲ {label(ccw)} / ⟳ {label(cw)}'
        cells.append(f'<div class="{" ".join(cls)}" style="{style}" title="{html.escape(title)}">'
                     f'<span>{html.escape(text)}</span></div>')
    knobs = ''.join(
        f'<div class="knob"><b>{"Left" if s == 0 else "Right"} knob</b> ⟲ {html.escape(knob_label(ccw))} &nbsp;·&nbsp; ⟳ {html.escape(knob_label(cw))}</div>'
        for s, (ccw, cw) in enumerate(enc[lname]))
    sections.append(f'''
<section style="--c:{colour}">
  <header><span class="dot"></span><h2>{name}</h2><span class="how">{html.escape(how)}</span>
  <span class="led">LED colour</span></header>
  <div class="board" style="width:{W}px;height:{H}px">{''.join(cells)}</div>
  <div class="knobs">{knobs}</div>
</section>''')

page = f'''<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8">
<title>Sofle RGB – keymap layers</title>
<style>
:root {{ color-scheme: dark; }}
body {{ margin:0; padding:32px; background:#14151a; color:#e6e6ea; font:14px/1.4 system-ui, sans-serif; }}
h1 {{ margin:0 0 4px; font-size:22px; }}
p.sub {{ margin:0 0 20px; color:#9a9aa6; }}
.legend {{ display:flex; flex-wrap:wrap; gap:14px; margin-bottom:24px; color:#b8b8c2; font-size:13px; }}
.legend i {{ display:inline-block; width:14px; height:14px; border-radius:3px; vertical-align:-2px; margin-right:6px; }}
section {{ background:#1c1d24; border:1px solid #2a2b35; border-top:4px solid var(--c); border-radius:10px;
  padding:16px 20px 18px; margin-bottom:22px; width:max-content; }}
header {{ display:flex; align-items:center; gap:12px; margin-bottom:14px; }}
header h2 {{ margin:0; font-size:18px; letter-spacing:.04em; }}
.dot {{ width:14px; height:14px; border-radius:50%; background:var(--c); box-shadow:0 0 10px var(--c); }}
.how {{ color:#9a9aa6; }}
.led {{ margin-left:auto; font-size:12px; color:#9a9aa6; padding:2px 8px; border-radius:10px; border:1px solid var(--c); }}
.board {{ position:relative; }}
.key {{ position:absolute; box-sizing:border-box; border-radius:7px; background:#2c2e38; border:1px solid #3a3c48;
  display:flex; align-items:center; justify-content:center; text-align:center; padding:2px;
  font-size:12px; font-weight:600; line-height:1.15; overflow:hidden; }}
.key.trans {{ background:transparent; border:1px dashed #3a3c48; color:#5d5f6c; font-weight:400; }}
.key.none {{ background:#191a20; border-color:#23242c; }}
.key.mod {{ background:#353845; color:#c9cbe0; }}
.key.layer {{ background:color-mix(in srgb, var(--c) 45%, #2c2e38); border-color:var(--c); color:#fff; }}
.key.nav {{ background:#2d3a33; border-color:#3f5a4a; color:#bfe9cf; }}
.key.big {{ font-size:16px; }}
.key.rgb {{ background:#3a2f45; border-color:#5b4670; color:#e2ccff; }}
.key.danger {{ background:#4a2326; border-color:#7a3036; color:#ffc9cc; }}
.key.enc {{ border-radius:50%; outline:2px solid #6b6d7c; outline-offset:2px; }}
.knobs {{ display:flex; gap:28px; margin-top:12px; color:#b8b8c2; font-size:13px; }}
.knobs b {{ color:#e6e6ea; margin-right:4px; }}
footer {{ color:#6f7080; font-size:12px; margin-top:8px; }}
</style></head><body>
<h1>Sofle RGB – keymap layers</h1>
<p class="sub">Generated from <code>keyboards/sofle/keymaps/rgb_bonsoirq_via/keymap.c</code>. Hover a key for its keycode.
The circled keys are the encoder push-buttons; knob rotation is listed under each layer.</p>
<div class="legend">
  <span><i style="background:#2c2e38;border:1px solid #3a3c48"></i>Key</span>
  <span><i style="border:1px dashed #5d5f6c"></i>Transparent (uses the base key, shown dimmed)</span>
  <span><i style="background:#191a20;border:1px solid #2a2b35"></i>Does nothing</span>
  <span><i style="background:#6a5a9a"></i>Layer key</span>
  <span><i style="background:#353845"></i>Modifier</span>
  <span><i style="background:#2d3a33"></i>Navigation</span>
  <span><i style="background:#3a2f45"></i>RGB control</span>
  <span><i style="background:#4a2326"></i>System (bootloader, reboot, EEPROM)</span>
</div>
{''.join(sections)}
<footer>Note: with VIA enabled, the keymap stored on the keyboard can differ from keymap.c if it was edited in VIA.</footer>
</body></html>'''
open(out, 'w').write(page)
print('wrote', out, [n for n, _ in layers])
