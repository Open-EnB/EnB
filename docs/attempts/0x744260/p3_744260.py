HYPOTHESIS = ('N25 p3 (0x744260): Render 0x744690 went exact tonight when tm moved from function scope (after an early return) '
              'into an if block: VC6 schedules / allocates by a local\'s scope. Here every walk\'s locals are function scope '
              'but the third list\'s next (the one walk that matches); the shape form (the client\'s back edge, this / '
              '&EffectList swapped) with each walk\'s locals in their own block.')
FILE = 'app/client/sclient.cpp'
SYMBOL = 'SpaceClientClass::Process_AI'
ADDRESS = 0x744260
OBJ = ('\tHashNodeClass<ClientObjectClass *> *node = ObjectList.First_Valid();\t// NAME 2 builder\n'
       '\twhile (node && node->Next()) {\n'
       '\t\tnode->Get_Record()->Unknown_20();\n'
       '\t\tnode = node->Next();\n'
       '\t}\n')
OBJB = '\t{\n' + OBJ + '\t}\n'
EOLD = ('\tHashNodeClass<EffectClass *> *enode = EffectList.First_Valid(); HashNodeClass<EffectClass *> *next;\t// NAME 2 builder [enode, next]\n'
        '\tif (enode) {\n'
        '\t\twhile ((next = enode->Next()) != NULL) {\n'
        '\t\t\tEffectClass *effect = enode->Get_Record();\t// NAME 2 builder\n'
        '\t\t\tif (!effect->Unknown_6E6AD0()) {\n'
        '\t\t\t\tEffectList.Remove(enode);\n'
        '\t\t\t\tUnknown_6E6A90(effect);\n'
        '\t\t\t}\n'
        '\t\t\tenode = next;\n'
        '\t\t}\n'
        '\t}\n')
SHAPE_IN = ('\tHashNodeClass<EffectClass *> *enode = EffectList.First_Valid();\n'
            '\twhile (enode && enode->Next()) {\n'
            '\t\tHashNodeClass<EffectClass *> *next = enode->Next();\n'
            '\t\tEffectClass *effect = enode->Get_Record();\n'
            '\t\tif (!effect->Unknown_6E6AD0()) {\n'
            '\t\t\tEffectList.Remove(enode);\n'
            '\t\t\tUnknown_6E6A90(effect);\n'
            '\t\t}\n'
            '\t\tenode = next;\n'
            '\t}\n')
SHAPE_FN = ('\tHashNodeClass<EffectClass *> *enode = EffectList.First_Valid(); HashNodeClass<EffectClass *> *next;\n'
            '\twhile (enode && enode->Next()) {\n'
            '\t\tnext = enode->Next();\n'
            '\t\tEffectClass *effect = enode->Get_Record();\n'
            '\t\tif (!effect->Unknown_6E6AD0()) {\n'
            '\t\t\tEffectList.Remove(enode);\n'
            '\t\t\tUnknown_6E6A90(effect);\n'
            '\t\t}\n'
            '\t\tenode = next;\n'
            '\t}\n')
ROLD = ('\tVector3 position = (MainView->Unknown_7C())->Get_Position();\t// NAME 2 builder: the main view camera\'s position\n'
        '\tHashNodeClass<Unknown86CRecordClass *> *rnode = InfluenceList.First_Valid();\t// NAME 2 builder\n')
RLOOP_END = '\t\trnode = next;\n\t}\n}\n'
def blk(s):
    return '\t{\n' + s + '\t}\n'
FORMS = {
    'shape_in': [(EOLD, SHAPE_IN)],
    'shape_in_blk': [(EOLD, blk(SHAPE_IN))],
    'shape_fn_blk': [(EOLD, blk(SHAPE_FN))],
    'shape_in_blk_obj': [(EOLD, blk(SHAPE_IN)), (OBJ, OBJB)],
    'shape_in_all_blk': [(EOLD, blk(SHAPE_IN)), (OBJ, OBJB), (ROLD, '\t{\n' + ROLD), (RLOOP_END, '\t\trnode = next;\n\t}\n\t}\n}\n')],
    'base_all_blk': [(EOLD, blk(EOLD)), (OBJ, OBJB), (ROLD, '\t{\n' + ROLD), (RLOOP_END, '\t\trnode = next;\n\t}\n\t}\n}\n')],
    'shape_in_third_blk': [(EOLD, SHAPE_IN), (ROLD, '\t{\n' + ROLD), (RLOOP_END, '\t\trnode = next;\n\t}\n\t}\n}\n')],
    'shape_for_blk': [(EOLD, '\tfor (HashNodeClass<EffectClass *> *enode = EffectList.First_Valid(); enode && enode->Next(); ) {\n'
                            '\t\tHashNodeClass<EffectClass *> *next = enode->Next();\n'
                            '\t\tEffectClass *effect = enode->Get_Record();\n'
                            '\t\tif (!effect->Unknown_6E6AD0()) {\n'
                            '\t\t\tEffectList.Remove(enode);\n'
                            '\t\t\tUnknown_6E6A90(effect);\n'
                            '\t\t}\n'
                            '\t\tenode = next;\n'
                            '\t}\n')],
}
