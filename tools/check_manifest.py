"""Checks recomplauncher.json: the schema (when a copy is given), and that every settings key and value exists in a config.json the game wrote.
Usage: python3 tools/check_manifest.py <config.json written by the game> [recomplauncher.schema.json]"""
import json, sys, re
m = json.load(open('recomplauncher.json')); c = json.load(open(sys.argv[1])); bad = []
if len(sys.argv) > 2:
    import jsonschema; bad += [f'{list(e.path)}: {e.message}' for e in jsonschema.Draft7Validator(json.load(open(sys.argv[2]))).iter_errors(m)]
src = open('src/engine/EngineConfig.hpp').read()
def look(key):
    v = c
    for p in key.split('/'): v = v[p]
    return v
for s in m['settings']:
    keys = {k for ch in s.get('choices', []) for k in ch['set']} | ({s['slider']['key']} if 'slider' in s else set())
    if keys != set(s['defaults']): bad.append(f"{s['id']}: defaults do not cover the same keys")
    for k in keys:
        try: now = look(k)
        except KeyError: bad.append(f"{s['id']}: unknown key {k}"); continue
        if json.loads(s['defaults'][k]) != now: bad.append(f"{s['id']}: default of {k} is {now}, not {s['defaults'][k]}")
        for ch in s.get('choices', []):
            v = json.loads(ch['set'][k])
            if type(v) != type(now): bad.append(f"{s['id']}: {k} has the wrong type")
            if isinstance(v, str) and f'"{v}"' not in src: bad.append(f"{s['id']}: the game does not know {k}={v}")
print('\n'.join(bad) or f"recomplauncher.json: ok ({len(m['settings'])} settings)"); sys.exit(bool(bad))
