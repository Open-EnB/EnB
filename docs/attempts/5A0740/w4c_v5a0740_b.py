HYPOTHESIS = ('0x5A0740 on ai_id (auto_inline(off) on 0x5A02E0 + the ShipID local: 22 rows, register-only in the last block): the client loads the vtables edx-then-eax, '
              'the mode through ecx / edx and sets the result through cl; forms of the 1C / 18 test (night 2026-11-28 lever 7 !bool(a || b), nested ifs, ||), lever 2 (block-scoped self), '
              'a mode local, a busy local, ternaries')
FILE = 'app/client/ui_inv.cpp'
SYMBOL = 'UIInvClass::Unknown_5A0740'
ADDRESS = 0x5A0740

src = open('app/client/ui_inv.cpp', encoding='utf-8').read()
AI1 = ('\n\n// 0x5A02E0\nbool UIInvClass::Unknown_5A02E0(bool arg)\n', '\n#pragma auto_inline(off)\n// 0x5A02E0\nbool UIInvClass::Unknown_5A02E0(bool arg)\n')
AI2 = ('return(InvTransaction->Unknown_690AA0(InvType, slot, num, true, 1, -1));\n}\n\n', 'return(InvTransaction->Unknown_690AA0(InvType, slot, num, true, 1, -1));\n}\n#pragma auto_inline(on)\n')
ID = ('\t\t\tsclient->Send_Packet(&UseInventoryPacketClass(sclient->ShipID, InvType, from_slot));',
      '\t\t\tunsigned game_id; sclient->Send_Packet(&UseInventoryPacketClass(game_id = sclient->ShipID, InvType, from_slot));')
BASE = [AI1, AI2, ID]
T = '\t\t\t\tif (!target->Unknown_1C() && !target->Unknown_18()) return(handled);\n\t\t\t\tUnknown_5A0EB0(from_slot, SlotDrag->Unknown1C);\n'
RB = '\t\t\treturn(!Is_Busy());\n\t\t}\n\t}\n\treturn(handled);\n}'
for a, b in BASE + [(T, ''), (RB, '')]:
    assert src.count(a) == 1, a

def t(s):
    return [(T, s)]
def r(s):
    return [(RB, s + '\n\t\t}\n\t}\n\treturn(handled);\n}')]

FORMS = {
    'or_else': t('\t\t\t\tif (target->Unknown_1C() || target->Unknown_18()) Unknown_5A0EB0(from_slot, SlotDrag->Unknown1C);\n\t\t\t\telse return(handled);\n'),
    'or_not': t('\t\t\t\tif (!(target->Unknown_1C() || target->Unknown_18())) return(handled);\n\t\t\t\tUnknown_5A0EB0(from_slot, SlotDrag->Unknown1C);\n'),
    'or_bool': t('\t\t\t\tif (!bool(target->Unknown_1C() || target->Unknown_18())) return(handled);\n\t\t\t\tUnknown_5A0EB0(from_slot, SlotDrag->Unknown1C);\n'),
    'and_bool': t('\t\t\t\tif (bool(!target->Unknown_1C() && !target->Unknown_18())) return(handled);\n\t\t\t\tUnknown_5A0EB0(from_slot, SlotDrag->Unknown1C);\n'),
    'nest': t('\t\t\t\tif (!target->Unknown_1C()) if (!target->Unknown_18()) return(handled);\n\t\t\t\tUnknown_5A0EB0(from_slot, SlotDrag->Unknown1C);\n'),
    'mode': t('\t\t\t\tif (!target->Unknown_1C() && !target->Unknown_18()) return(handled);\n\t\t\t\tint mode = SlotDrag->Unknown1C; Unknown_5A0EB0(from_slot, mode);\n'),
    'self': t('\t\t\t\tif (!target->Unknown_1C() && !target->Unknown_18()) return(handled);\n\t\t\t\t{ UIInvClass *self = this; self->Unknown_5A0EB0(from_slot, self->SlotDrag->Unknown1C); }\n'),
    'tgt': t('\t\t\t\tGadgetClass *g = target; if (!g->Unknown_1C() && !g->Unknown_18()) return(handled);\n\t\t\t\tUnknown_5A0EB0(from_slot, SlotDrag->Unknown1C);\n'),
    'busy': r('\t\t\tbool busy = Is_Busy(); return(!busy);'),
    'busy_q': r('\t\t\treturn(Is_Busy() ? false : true);'),
    'busy_h': r('\t\t\thandled = !Is_Busy(); return(handled);'),
    'busy_if': r('\t\t\tif (Is_Busy()) return(false); return(true);'),
}
for k in list(FORMS):
    FORMS[k] = BASE + FORMS[k]
FORMS['ai_id'] = list(BASE)
