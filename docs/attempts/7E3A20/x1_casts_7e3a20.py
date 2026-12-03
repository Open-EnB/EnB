HYPOTHESIS = ('X1 0x7E3A20 batch 1 (F2 lever: an integer push hoisted only inside its 80-instruction scheduler piece; a '
              '(float) cast is one more pre-schedule instruction without code): the client pushes &lm before the last '
              'Row[2][3] fstp; pos (a dead copy, D302) supplies elided stores today. Forms without pos plus casts on dist, '
              'the clip sum, the lift; with pos plus casts; probes')
FILE = 'app/client/avatar_pip.cpp'
SYMBOL = 'AvatarPipClass::Update_Avatar'
ADDRESS = 0x7E3A20

POS = '\t\tVector3 pos = cam.Get_Translation();\n'
DL = '\t\tVector3 delta = cam.Get_Translation() - target; float dist = delta.Length();\n'
CL = '\t\tCamera->Set_Clip_Planes(0.1f, dist + dist);\n'
TR = '\t\tlm.Translate(0.0f, dist * 1.5f, dist * 1.5f);\n'
NOPOS = (POS, '\n')

FORMS = {
    'nopos': [NOPOS],
    'nopos_dcast': [NOPOS, (DL, '\t\tVector3 delta = cam.Get_Translation() - target; float dist = (float)delta.Length();\n')],
    'nopos_clip': [NOPOS, (CL, '\t\tCamera->Set_Clip_Planes(0.1f, (float)(dist + dist));\n')],
    'nopos_lift': [NOPOS, (TR, '\t\tlm.Translate(0.0f, (float)(dist * 1.5f), (float)(dist * 1.5f));\n')],
    'nopos_lift1': [NOPOS, (TR, '\t\tlm.Translate(0.0f, (float)(dist * 1.5f), dist * 1.5f);\n')],
    'nopos_dc_clip': [NOPOS, (DL, '\t\tVector3 delta = cam.Get_Translation() - target; float dist = (float)delta.Length();\n'),
                      (CL, '\t\tCamera->Set_Clip_Planes(0.1f, (float)(dist + dist));\n')],
    'nopos_sub': [NOPOS, (DL, '\t\tVector3 delta = cam.Get_Translation(); delta -= target; float dist = delta.Length();\n')],
    'pos_lift': [(TR, '\t\tlm.Translate(0.0f, (float)(dist * 1.5f), (float)(dist * 1.5f));\n')],
    'pos_lift1': [(TR, '\t\tlm.Translate(0.0f, (float)(dist * 1.5f), dist * 1.5f);\n')],
    'pos_clip': [(CL, '\t\tCamera->Set_Clip_Planes(0.1f, (float)(dist + dist));\n')],
    'pos_k1': [(TR, TR.rstrip('\n') + ' changed = changed;\n')],
}
HYPOTHESIS = ('X1 0x7E3A20 batch 2: batch 1 found Set_Clip_Planes(0.1f, (float)(dist + dist)) exact with the dead pos copy '
              'kept; give pos a real use (the delta from pos instead of a second Get_Translation) so no dead copy holds it')
FILE = 'app/client/avatar_pip.cpp'
SYMBOL = 'AvatarPipClass::Update_Avatar'
ADDRESS = 0x7E3A20

POS = '\t\tVector3 pos = cam.Get_Translation();\n'
DL = '\t\tVector3 delta = cam.Get_Translation() - target; float dist = delta.Length();\n'
CL = '\t\tCamera->Set_Clip_Planes(0.1f, dist + dist);\n'
CLC = (CL, '\t\tCamera->Set_Clip_Planes(0.1f, (float)(dist + dist));\n')

FORMS = {
    'use_pos_clip': [CLC, (DL, '\t\tVector3 delta = pos - target; float dist = delta.Length();\n')],
    'use_pos': [(DL, '\t\tVector3 delta = pos - target; float dist = delta.Length();\n')],
    'pos_ref_clip': [CLC, (POS, '\t\tconst Vector3 &pos = cam.Get_Translation();\n'),
                     (DL, '\t\tVector3 delta = pos - target; float dist = delta.Length();\n')],
    'pos_len_clip': [CLC, (DL, '\t\tfloat dist = (pos - target).Length();\n')],
    'pos_sub_clip': [CLC, (DL, '\t\tVector3 delta = pos; delta -= target; float dist = delta.Length();\n')],
    'pos_eq_clip': [CLC, (POS, '\t\tVector3 pos; pos = cam.Get_Translation();\n'),
                    (DL, '\t\tVector3 delta = pos - target; float dist = delta.Length();\n')],
    'pos_gt_clip': [CLC, (POS, '\t\tVector3 pos; cam.Get_Translation(&pos);\n'),
                    (DL, '\t\tVector3 delta = pos - target; float dist = delta.Length();\n')],
}
