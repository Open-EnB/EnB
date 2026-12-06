HYPOTHESIS = ('N25 r1 (0x744690): mclient 0x7ECDC0 (exact) has the same Matrix3D tm = camera->Get_Transform() and gets the '
              'client\'s interleaved copy; Render differs after the copy: tm[2][3] read through Vector4::operator[] '
              '((&X)[i]: a pointer into tm) and the early return. Lever 1 (copy order follows where values are defined '
              'and how tm is read): the z read as Row[2].W / Get_Z_Translation / Get_Translation().Z, the tail in a block.')
FILE = 'app/client/sclient.cpp'
SYMBOL = 'SpaceClientClass::Render'
ADDRESS = 0x744690
Z = '\t\tfloat z = tm[2][3];\t// NAME 2 builder\n'
RET = '\tif (camera == NULL) {\n\t\treturn;\n\t}\n\tMatrix3D tm'
END = '\t}\n\tSoundLibrary::On_Frame_Update();\n}\n'
FORMS = {
    'z_getz': [(Z, '\t\tfloat z = tm.Get_Z_Translation();\t// NAME 2 builder\n')],
    'z_roww': [(Z, '\t\tfloat z = tm[2].W;\t// NAME 2 builder\n')],
    'z_gettrans': [(Z, '\t\tfloat z = tm.Get_Translation().Z;\t// NAME 2 builder\n')],
    'z_inline_getz': [(Z, ''), ('\t\tSectorSound->Update(CurrentTime, z);\n', '\t\tSectorSound->Update(CurrentTime, tm.Get_Z_Translation());\n')],
    'z_inline_idx': [(Z, ''), ('\t\tSectorSound->Update(CurrentTime, z);\n', '\t\tSectorSound->Update(CurrentTime, tm[2][3]);\n')],
    'block_getz': [(RET, '\tif (camera != NULL) {\n\tMatrix3D tm'),
                   (Z, '\t\tfloat z = tm.Get_Z_Translation();\t// NAME 2 builder\n'),
                   (END, '\t}\n\tSoundLibrary::On_Frame_Update();\n\t}\n}\n')],
    'block_idx': [(RET, '\tif (camera != NULL) {\n\tMatrix3D tm'),
                  (END, '\t}\n\tSoundLibrary::On_Frame_Update();\n\t}\n}\n')],
}
