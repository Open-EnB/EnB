HYPOTHESIS = ('0x5A0740 on ai_id (22 rows: the last block scratch registers): day levers (a reference local for a member argument, f(p->a) with p dying into a register, '
              'T *const & slot reference) and night 2026-11-28 lever 7 (negation forms) on the 0x5A0EB0 call and the final !Is_Busy()')
FILE = 'app/client/ui_inv.cpp'
SYMBOL = 'UIInvClass::Unknown_5A0740'
ADDRESS = 0x5A0740

src = open('app/client/ui_inv.cpp', encoding='utf-8').read()
AI1 = ('\n\n// 0x5A02E0\nbool UIInvClass::Unknown_5A02E0(bool arg)\n', '\n#pragma auto_inline(off)\n// 0x5A02E0\nbool UIInvClass::Unknown_5A02E0(bool arg)\n')
AI2 = ('return(InvTransaction->Unknown_690AA0(InvType, slot, num, true, 1, -1));\n}\n\n', 'return(InvTransaction->Unknown_690AA0(InvType, slot, num, true, 1, -1));\n}\n#pragma auto_inline(on)\n')
ID = ('\t\t\tsclient->Send_Packet(&UseInventoryPacketClass(sclient->ShipID, InvType, from_slot));',
      '\t\t\tunsigned game_id; sclient->Send_Packet(&UseInventoryPacketClass(game_id = sclient->ShipID, InvType, from_slot));')
BASE = [AI1, AI2, ID]
C = '\t\t\t\tUnknown_5A0EB0(from_slot, SlotDrag->Unknown1C);\n'
RB = '\t\t\treturn(!Is_Busy());\n\t\t}\n\t}\n\treturn(handled);\n}'
for a, b in BASE + [(C, ''), (RB, '')]:
    assert src.count(a) == 1, a
def c(s):
    return [(C, '\t\t\t\t' + s + '\n')]
def r(s):
    return [(RB, '\t\t\t' + s + '\n\t\t}\n\t}\n\treturn(handled);\n}')]
FORMS = {
    'c_ref': c('const int &mode = SlotDrag->Unknown1C; Unknown_5A0EB0(from_slot, mode);'),
    'c_dref': c('DragSlotDataClass *const &drag = SlotDrag; Unknown_5A0EB0(from_slot, drag->Unknown1C);'),
    'c_dloc': c('DragSlotDataClass *drag = SlotDrag; Unknown_5A0EB0(from_slot, drag->Unknown1C);'),
    'c_this': c('this->Unknown_5A0EB0(from_slot, this->SlotDrag->Unknown1C);'),
    'c_slot': c('int slot = from_slot; Unknown_5A0EB0(slot, SlotDrag->Unknown1C);'),
    'c_ret': c('if (Unknown_5A0EB0(from_slot, SlotDrag->Unknown1C)) {}'),
    'r_eqf': r('return(Is_Busy() == false);'),
    'r_exp': r('return(!(InvTransaction->State != 0 || InvTransaction->Unknown_6910C0()));'),
    'r_tr': r('InvTransactionClass *tr = InvTransaction; return(!(tr->State != 0 || tr->Unknown_6910C0()));'),
    'r_and': r('return(InvTransaction->State == 0 && !InvTransaction->Unknown_6910C0());'),
    'r_bool': r('return(!bool(Is_Busy()));'),
}
for k in list(FORMS):
    FORMS[k] = BASE + FORMS[k]
