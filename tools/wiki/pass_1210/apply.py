"""Applies the build 204 wiki pass to a copy of the live wiki.json through the real wiki.rs (wikitest harness).

python apply.py <live wiki.json> <out wiki.json> [edits.json ...]
- edits.json: {"edits": [{"slug", "field": "section"|"lead"|"infobox", "h", "old", "new"} | {"slug", "field": "infobox", "band", "k", "new"}]}
  (the page-by-page 204 audit); then pages.ADDS (screenshot slots, BRAWL 204 lines); then pages.NEW_PAGES; then the hidden
  screenshot checklist built from every page.
Every page goes through action "save" exactly like the editor: validation runs and translations are kept. An edit whose old
text is not found exactly once is reported and skipped. Safe to re-run on its own output (it changes nothing the second time)."""
import copy, json, os, shutil, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pages  # noqa: E402

EXE = os.environ.get('WIKITEST', 'E:/ClaudeTLOU/rs-target-wikitest/release/wikitest.exe')
src, out, edit_files = sys.argv[1], sys.argv[2], sys.argv[3:]
shutil.copy(src, out)
body = out + '.body.json'


def run(*args):
    r = subprocess.run([EXE, out] + list(args), capture_output=True, text=True, encoding='utf-8')
    try:
        return json.loads(r.stdout)
    except ValueError:
        sys.exit('harness: %r %r' % (r.stdout[:500], r.stderr[:500]))


def save(page, old):
    json.dump({'action': 'save', 'old': old, 'page': page}, open(body, 'w', encoding='utf-8'), ensure_ascii=False)
    r = run('apply', 'admin', body)
    ok = r.get('status', 200) == 200 and 'error' not in r
    print(('OK   ' if ok else 'FAIL ') + page['slug'], '' if ok else r)
    return ok


def editable(p):
    p = copy.deepcopy(p)
    p.pop('tr', None)
    p.pop('updated', None)
    return p


def sec(p, h):
    for s in p['sections']:
        if s['h'] == h:
            return s
    return None


skipped = []


def swap(p, where, field, old, new):
    have = field.get(where) or ''
    if old.endswith('\n') and have.count(old) == 0 and have.endswith(old[:-1]):
        old, new = old[:-1], new[:-1] if new.endswith('\n') else new      # the section's last line has no newline
    if new and new.rstrip('\n') in have and (old.rstrip('\n') in new or have.count(old) == 0):
        return True                        # already applied (re-run)
    if have.count(old) != 1:
        skipped.append('%s %s: %d x %r' % (p['slug'], where, have.count(old), old[:70]))
        return False
    field[where] = have.replace(old, new)
    return True


cur = {p['slug']: p for p in run('admin')['pages']}
work = {}


def get(slug):
    if slug not in work:
        if slug not in cur:
            skipped.append('%s: no such page' % slug)
            return None
        work[slug] = editable(cur[slug])
    return work[slug]


# 1. the audit's edits
for f in edit_files:
    for e in json.load(open(f, encoding='utf-8'))['edits']:
        p = get(e['slug'])
        if p is None:
            continue
        if e['field'] == 'lead':
            swap(p, 'lead', p, e['old'], e['new'])
        elif e['field'] == 'section':
            s = sec(p, e['h'])
            if s is None:
                skipped.append('%s: no section %r' % (e['slug'], e['h']))
                continue
            swap(p, 'text', s, e['old'], e['new'])
        elif e['field'] == 'infobox':
            rows = [r for b in (p.get('infobox') or {}).get('bands', []) if b.get('name', '') == e.get('band', '') for r in b['rows'] if r['k'] == e['k']]
            if len(rows) != 1:
                skipped.append('%s infobox %r/%r: %d rows' % (e['slug'], e.get('band'), e['k'], len(rows)))
                continue
            rows[0]['v'] = e['new']

# 2. screenshot slots and page additions
for slug, op, h, payload in pages.ADDS:
    p = get(slug)
    if p is None:
        continue
    if op == 'replace':
        s = sec(p, h)
        if s is None:
            skipped.append('%s: no section %r' % (slug, h))
            continue
        swap(p, 'text', s, payload[0], payload[1])
    elif op == 'append':
        s = sec(p, h)
        if s is None:
            skipped.append('%s: no section %r' % (slug, h))
        elif payload not in s['text']:
            s['text'] = s['text'].rstrip('\n') + '\n\n' + payload
    elif op in ('append_first', 'append_last'):
        s = p['sections'][0 if op == 'append_first' else -1]
        if payload not in s['text']:
            s['text'] = (payload + '\n\n' + s['text']) if op == 'append_first' else (s['text'].rstrip('\n') + '\n\n' + payload)
    elif op == 'infobox':
        bname, k, v = payload
        rows = [r for b in (p.get('infobox') or {}).get('bands', []) if b.get('name', '') == bname for r in b['rows'] if r['k'] == k]
        if len(rows) != 1:
            skipped.append('%s infobox %r/%r: %d rows' % (slug, bname, k, len(rows)))
        else:
            rows[0]['v'] = v
    elif op == 'section_after':
        nh, text = payload
        if sec(p, nh) is None:
            i = next((n for n, s in enumerate(p['sections']) if s['h'] == h), None)
            if i is None:
                skipped.append('%s: no section %r' % (slug, h))
            else:
                p['sections'].insert(i + 1, {'h': nh, 'text': text.strip('\n')})

fails = 0
for slug, p in work.items():
    if p != editable(cur[slug]):
        fails += not save(p, slug)

# 3. new pages
cur = {p['slug']: p for p in run('admin')['pages']}
for p in pages.NEW_PAGES:
    if p['slug'] in cur and all(cur[p['slug']].get(k) == v for k, v in p.items()):
        continue
    fails += not save(p, p['slug'] if p['slug'] in cur else '')

# 4. the editors' screenshot checklist, from every page as saved
cur = run('admin')['pages']
ck = pages.checklist([p for p in cur if p['slug'] != 'screenshots-needed'])
old = next((p for p in cur if p['slug'] == 'screenshots-needed'), None)
if not old or any(old.get(k) != v for k, v in ck.items()):
    fails += not save(ck, 'screenshots-needed' if old else '')

d = json.load(open(out, encoding='utf-8'))
print('pages %d public %s fails %d skipped %d' % (len(d['pages']), d.get('public'), fails, len(skipped)))
for s in skipped:
    print('SKIP', s)
if os.path.exists(body):
    os.remove(body)
