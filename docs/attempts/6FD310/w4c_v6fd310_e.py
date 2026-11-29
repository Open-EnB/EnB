HYPOTHESIS = ('0x6FD310 e: the client tests ProjDecalAssetID with jl to the Clear_Decal_Slot block placed after the generator block (if (id >= 0) generator else clear); '
              'on c ifn (find returning NULL after the assert: 41 rows) and on f1 / base')
FILE = 'app/client/co.cpp'
SYMBOL = 'ClientObjectClass::Unknown_6FD310'
ADDRESS = 0x6FD310

exec(open('docs/attempts/6FD310/w4c_v6fd310_c.py').read().split('FORMS = {}')[0].split("ADDRESS = 0x6FD310", 1)[1])

T = '\t' * 6
OLDD = (T + 'if (decal.ProjDecalAssetID < 0) {\n' + T + '\tClear_Decal_Slot(pool, slot);\n' + T + '} else {\n'
        + T + '\tGenerator_PoolID = pool;\n' + T + '\tGenerator_SlotID = slot;\n' + T + '\tDecalGeneratorClass *generator = Lock_Decal_Generator();\n'
        + T + '\tproj_decal_manager->Unknown_7633E0(generator, decal, RenderObject);\n' + T + '\tRenderObject->Create_Decal(generator);\n'
        + T + '\tUnlock_Decal_Generator(generator);\n' + T + '}\n')
assert src.count(OLDD) == 1
NEWD = (T + 'if (decal.ProjDecalAssetID >= 0) {\n'
        + T + '\tGenerator_PoolID = pool;\n' + T + '\tGenerator_SlotID = slot;\n' + T + '\tDecalGeneratorClass *generator = Lock_Decal_Generator();\n'
        + T + '\tproj_decal_manager->Unknown_7633E0(generator, decal, RenderObject);\n' + T + '\tRenderObject->Create_Decal(generator);\n'
        + T + '\tUnlock_Decal_Generator(generator);\n' + T + '} else {\n' + T + '\tClear_Decal_Slot(pool, slot);\n' + T + '}\n')
SW = (OLDD, NEWD)
FORMS = {
    'ifn_sw': [(CMT, find('ifn') + pool() + '\t' + CMT), (OLD, NEW), (BF, BN), SW],
    'f1_sw': [(CMT, find('cur') + pool() + '\t' + CMT), (OLD, NEW), (BF, BN), SW],
    'sw': [SW],
}
