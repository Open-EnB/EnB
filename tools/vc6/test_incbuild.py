"""Tests for the incremental build's stamp logic (incbuild.py; no compiler, no VM).

    python -m unittest discover -s tools/vc6 -p "test_incbuild.py"
"""
import os
import sys
import tempfile
import unittest

os.environ.pop('ENB_VC6_LOCAL', None)     # never the workstation's real junctions from a test
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import incbuild as ib  # noqa: E402

SET = {'lib': 'app', 'cmds': ['/nologo /c'], 'listings': False}


def stamp(sources, inputs=None, yx=(), objects=None, settings=SET):
    objs = objects if objects is not None else {ib.obj_name(r): [100, 1] for r in sources}
    return {'version': ib.VERSION, 'settings': dict(settings), 'inputs': dict(inputs or {'h:\\a.h': 'H1'}),
            'sources': {r: list(v) for r, v in sources.items()}, 'yx_chunks': [list(c) for c in yx], 'objects': objs}


SRC = {'app\\a.cpp': ['A', 'cmd', 'e:\\a.cpp'], 'app\\b.cpp': ['B', 'cmd', 'e:\\b.cpp'],
       'app\\y1.cpp': ['Y1', 'cmdyx', 'e:\\y1.cpp'], 'app\\y2.cpp': ['Y2', 'cmdyx', 'e:\\y2.cpp'],
       'app\\y3.cpp': ['Y3', 'cmdyx', 'e:\\y3.cpp']}
CHUNKS = [(False, ['app\\a.cpp', 'app\\b.cpp']), (True, ['app\\y1.cpp', 'app\\y2.cpp', 'app\\y3.cpp'])]
INPUTS = {'h:\\a.h': 'H1'}


def objs(sources):
    return {ib.obj_name(r): [100, 1] for r in sources}


class Plan(unittest.TestCase):
    def prev(self, **kw):
        return stamp(SRC, yx=[CHUNKS[1][1]], **kw)

    def plan(self, prev, sources=SRC, inputs=INPUTS, chunks=CHUNKS, objects=None, settings=SET):
        return ib.plan(prev, settings, sources, inputs, chunks, objects if objects is not None else objs(SRC))

    def test_nothing_changed_compiles_nothing(self):
        self.assertEqual(self.plan(self.prev()), ('inc', set(), []))

    def test_no_stamp_is_full(self):
        self.assertEqual(self.plan(None)[0], 'full')

    def test_setting_changed_is_full(self):
        how = self.plan(self.prev(), settings=dict(SET, listings=True))
        self.assertEqual(how[0], 'full')
        self.assertIn('listings', how[1])

    def test_header_changed_added_or_removed_is_full(self):
        for inputs in ({'h:\\a.h': 'H2'}, {'h:\\a.h': 'H1', 'h:\\new.h': 'N'}, {}):
            self.assertEqual(self.plan(self.prev(), inputs=inputs)[0], 'full', inputs)

    def test_object_folder_not_the_stamps_is_full(self):
        o = objs(SRC)
        o['a.obj'] = [101, 1]
        self.assertEqual(self.plan(self.prev(), objects=o)[0], 'full')
        o = objs(SRC)
        o['stray.obj'] = [1, 1]
        self.assertEqual(self.plan(self.prev(), objects=o)[0], 'full')

    def test_a_sources_command_changed_is_full(self):
        src = dict(SRC, **{'app\\a.cpp': ['A', 'cmd /Gh', 'e:\\a.cpp']})
        self.assertEqual(self.plan(self.prev(), sources=src)[0], 'full')

    def test_changed_plain_source_alone(self):
        src = dict(SRC, **{'app\\b.cpp': ['B2', 'cmd', 'e:\\b.cpp']})
        self.assertEqual(self.plan(self.prev(), sources=src), ('inc', {'app\\b.cpp'}, []))

    def test_cl_name_changed_recompiles_the_file(self):
        src = dict(SRC, **{'app\\b.cpp': ['B', 'cmd', 'e:\\B.cpp']})
        self.assertEqual(self.plan(self.prev(), sources=src), ('inc', {'app\\b.cpp'}, []))

    def test_changed_yx_member_redoes_its_whole_chunk(self):
        src = dict(SRC, **{'app\\y2.cpp': ['Y2b', 'cmdyx', 'e:\\y2.cpp']})
        self.assertEqual(self.plan(self.prev(), sources=src), ('inc', set(CHUNKS[1][1]), []))

    def test_yx_chunk_not_compiled_so_before_is_redone(self):
        chunks = [CHUNKS[0], (True, ['app\\y1.cpp', 'app\\y2.cpp']), (True, ['app\\y3.cpp'])]
        self.assertEqual(self.plan(self.prev(), chunks=chunks), ('inc', set(CHUNKS[1][1]), []))

    def test_added_and_removed_sources(self):
        src = dict(SRC)
        del src['app\\b.cpp']
        src['app\\c.cpp'] = ['C', 'cmd', 'e:\\c.cpp']
        chunks = [(False, ['app\\a.cpp', 'app\\c.cpp']), CHUNKS[1]]
        self.assertEqual(self.plan(self.prev(), sources=src, chunks=chunks), ('inc', {'app\\c.cpp'}, ['app\\b.cpp']))

    def test_removed_yx_member_redoes_the_chunk(self):
        src = dict(SRC)
        del src['app\\y3.cpp']
        chunks = [CHUNKS[0], (True, ['app\\y1.cpp', 'app\\y2.cpp'])]
        self.assertEqual(self.plan(self.prev(), sources=src, chunks=chunks),
                         ('inc', {'app\\y1.cpp', 'app\\y2.cpp'}, ['app\\y3.cpp']))

    def test_moved_source_of_the_same_object_name_is_compiled(self):
        src = dict(SRC)
        del src['app\\b.cpp']
        src['app\\sub\\b.cpp'] = ['B', 'cmd', 'e:\\sub\\b.cpp']
        how = self.plan(self.prev(), sources=src)
        self.assertEqual(how, ('inc', {'app\\sub\\b.cpp'}, ['app\\b.cpp']))

    def test_source_without_object_in_the_stamp_is_compiled(self):
        prev = stamp({k: v for k, v in SRC.items() if k != 'app\\a.cpp'}, yx=[CHUNKS[1][1]])
        o = objs(SRC)
        del o['a.obj']
        self.assertEqual(ib.plan(prev, SET, SRC, INPUTS, CHUNKS, o), ('inc', {'app\\a.cpp'}, []))


class Scan(unittest.TestCase):
    def test_inputs_prefilter_and_included_sources(self):
        with tempfile.TemporaryDirectory() as d:
            sub = os.path.join(d, 'inc')
            os.makedirs(sub)
            os.makedirs(os.path.join(d, '.work'))
            files = {'a.h': b'int a;', 'main.cpp': b'#include "main_client.cpp"\n', 'main_client.cpp': b'int w;',
                     'plain.cpp': b'int p;', os.path.join('inc', 'vector'): b'// stl', 'notes.txt': b'x',
                     os.path.join('.work', 'skip.h'): b'no'}
            for n, b in files.items():
                with open(os.path.join(d, n), 'wb') as f:
                    f.write(b)
            s = ib.scan([d, sub])
            got = {os.path.relpath(p, ib.norm(d)) for p in ib.header_inputs(s)}
            self.assertEqual(got, {'a.h', 'main_client.cpp', os.path.join('inc', 'vector')})
            self.assertEqual(s[ib.norm(os.path.join(d, 'main.cpp'))][3], ['main_client.cpp'])
            # an unchanged mtime and size reuse the entry; a content change with them changed is seen
            p = ib.norm(os.path.join(d, 'a.h'))
            fake = list(s[p])
            fake[2] = 'cached'
            self.assertEqual(ib.scan([d], prev={p: fake})[p][2], 'cached')
            with open(p, 'wb') as f:
                f.write(b'int a2;')
            self.assertNotEqual(ib.scan([d], prev=s)[p][2], s[p][2])

    def test_roots_drop_nested_folders(self):
        with tempfile.TemporaryDirectory() as d:
            os.makedirs(os.path.join(d, 'x', 'y'))
            self.assertEqual(ib.roots_of([os.path.join(d, 'x', 'y'), d, os.path.join(d, 'missing')]), [ib.norm(d)])


class Log(unittest.TestCase):
    FULL = ('Command line warning D4002 : ignoring unknown option\r\na.cpp\r\nb.cpp\r\n'
            'e:\\b.cpp(3) : warning C4101: x\r\nGenerating Code...\r\nkv.h(110) : warning C4700: v\r\nCompiling...\r\n'
            'c.cpp\r\nGenerating Code...\r\nd.cpp\r\n')
    NAMES = {'a.cpp', 'b.cpp', 'c.cpp', 'd.cpp'}

    def test_parse_keeps_code_generation_lines_per_batch(self):
        st = ib.parse_log(self.FULL, self.NAMES)
        self.assertEqual(st['pre'], ['Command line warning D4002 : ignoring unknown option'])
        self.assertEqual(st['blocks']['b.cpp'], ['b.cpp', 'e:\\b.cpp(3) : warning C4101: x'])
        self.assertEqual(st['batches'], [{'members': ['a.cpp', 'b.cpp'], 'c2': ['kv.h(110) : warning C4700: v']}])
        self.assertEqual(st['blocks']['d.cpp'], ['d.cpp'])

    def test_compose_counts_like_the_full_log(self):
        st = ib.parse_log(self.FULL, self.NAMES)
        text = ib.compose_log(st, ['a.cpp', 'b.cpp', 'c.cpp', 'd.cpp'])
        self.assertEqual(text.split('\r\n')[1:7], ['a.cpp', 'b.cpp', 'e:\\b.cpp(3) : warning C4101: x',
                                                     'Generating Code...', 'kv.h(110) : warning C4700: v',
                                                     'Compiling...'])
        self.assertEqual(ib.parse_log(text, self.NAMES)['blocks'], st['blocks'])

    def test_a_recompiled_files_warning_is_not_counted_twice(self):
        old = ib.parse_log(self.FULL, self.NAMES)
        new = ib.parse_log('a.cpp\r\nkv.h(110) : warning C4700: v\r\n', {'a.cpp'})   # a alone: its own C4700
        st = ib.update_log(old, new, {'a.cpp'}, set())
        text = ib.compose_log(st, ['a.cpp', 'b.cpp', 'c.cpp', 'd.cpp'])
        self.assertEqual(text.count('C4700'), 1)
        self.assertEqual(st['batches'], [])

    def test_a_kept_files_warning_stays_and_removed_files_go(self):
        old = ib.parse_log(self.FULL, self.NAMES)
        new = ib.parse_log('a.cpp\r\n', {'a.cpp'})          # a gives nothing now: b's batch keeps the line
        st = ib.update_log(old, new, {'a.cpp'}, {'d.cpp'})
        self.assertEqual(st['batches'], [{'members': ['b.cpp'], 'c2': ['kv.h(110) : warning C4700: v']}])
        self.assertNotIn('d.cpp', st['blocks'])
        st = ib.update_log(old, ib.merge_logs([]), set(), {'a.cpp', 'b.cpp'})
        self.assertEqual(st['batches'], [])


if __name__ == '__main__':
    unittest.main()
