HYPOTHESIS = '0x794A90 masked 9: the x87 / copy schedule of the file-local rotation helper follows its access spelling (found on 0x70E850 tonight: (*v)[i] terms reorder the inverse rotation); Unknown_Rotate spelt with v[i] / tm[i].X / Rotate_Vector-style, lines kept'
FILE = 'app/client/camctrl_pland.cpp'
SYMBOL = 'PLandCameraControllerClass::Unknown_794A90'
ADDRESS = 0x794A90

src = open(FILE, encoding='utf-8').read()
a = src.index('inline Vector3 Unknown_Rotate(')
b = src.index(') { return Vector3(', a)
c = src.index('); }', b) + 4
OLD = src[a:c]
assert src.count(OLD) == 1
HEAD = src[a:b] + ') { return Vector3('

def body(t):
    rows = []
    for r in range(3):
        rows.append(' + '.join('tm[%d][%d]*%s' % (r, k, t(k)) for k in range(3)))
    return HEAD + ', '.join(rows) + '); }'

def bodym(t, m):
    rows = []
    for r in range(3):
        rows.append(' + '.join('%s*%s' % (m(r, k), t(k)) for k in range(3)))
    return HEAD + ', '.join(rows) + '); }'

FORMS = {
    'v_idx': [(OLD, body(lambda k: 'v[%d]' % k))],
    'v_idx0': [(OLD, body(lambda k: 'v[0]' if k == 0 else 'v.' + 'XYZ'[k]))],
    'v_idx1': [(OLD, body(lambda k: 'v[1]' if k == 1 else 'v.' + 'XYZ'[k]))],
    'v_idx2': [(OLD, body(lambda k: 'v[2]' if k == 2 else 'v.' + 'XYZ'[k]))],
    'm_row': [(OLD, bodym(lambda k: 'v.' + 'XYZ'[k], lambda r, k: 'tm[%d].%s' % (r, 'XYZ'[k])))],
    'm_row_vidx': [(OLD, bodym(lambda k: 'v[%d]' % k, lambda r, k: 'tm[%d].%s' % (r, 'XYZ'[k])))],
}
