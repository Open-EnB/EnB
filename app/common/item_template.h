// Earth & Beyond client (reconstruction): app\common\item_template.h, the free functions of item_template.cpp
// (a PROVISIONAL file name, D137; client.h holds CItemTemplateClass). One declaration of each function other files
// call (audit 2026-11-29, item #2).
#ifndef ITEM_TEMPLATE_H  // NAME 2 builder [item_template.h]: named after item_template.cpp, the file that defines these
#define ITEM_TEMPLATE_H

class CItemTemplateClass;
class ClientClass;
class Matrix3D;

CItemTemplateClass *Find_Item_Template(int item_template_id, ClientClass *client);	// 0x8318B0: ClientClass's item template list's Find  // NAME 3 agree qwen+sonnet [item_template_id 2 builder, client 2 builder]; was Unknown_8318B0: neutral (D10) / ui_manu.cpp's FAIL_IF
void Parse_Matrix(Matrix3D &transform, const char *text);	// 0x831950 (cdecl): three rows of four comma-separated floats  // NAME 3 agree qwen+sonnet [transform 1 neutral, text 1 neutral]; was Unknown_831950: what 0x7251C0 passes

#endif // ITEM_TEMPLATE_H
