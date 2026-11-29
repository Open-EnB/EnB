HYPOTHESIS = "0x42FAC0: the client copies the head into the loop register before testing the copy (Remove's HeadNode test survives): the node local first defined by a separate statement / a block-scoped alias of the list (night lever 2) / the head read through Head() into a named local reassigned"
FILE = 'app/input/winmsg.cpp'
SYMBOL = 'Unknown_42FAC0'
ADDRESS = 0x42FAC0

SIG = 'void Unknown_42FAC0(int message, int (*handler)(int, int))\n{\n'
BODY = ("\t\tMessageHandlerStruct *entry = node->Data();\n\t\tif (entry->Message == message && entry->Handler == handler) {\n"
	"\t\t\t%s.Remove(entry);\n\t\t\tdelete entry;\n\t\t\treturn;\n\t\t}\n")

FORMS = {
	'head_local': SIG + "\tSLNode<MessageHandlerStruct> *head = Unknown_BDAAD8.Head();\n\tfor (SLNode<MessageHandlerStruct> *node = head; node != NULL; node = node->Next()) {\n" + BODY % 'Unknown_BDAAD8' + "\t}\n}\n",
	'ref_list': SIG + "\tSList<MessageHandlerStruct> &list = Unknown_BDAAD8;\n\tfor (SLNode<MessageHandlerStruct> *node = list.Head(); node != NULL; node = node->Next()) {\n" + BODY % 'list' + "\t}\n}\n",
	'node_null_first': SIG + "\tSLNode<MessageHandlerStruct> *node = NULL;\n\tfor (node = Unknown_BDAAD8.Head(); node != NULL; node = node->Next()) {\n" + BODY % 'Unknown_BDAAD8' + "\t}\n}\n",
	'entry_outer': SIG + "\tMessageHandlerStruct *entry;\n\tfor (SLNode<MessageHandlerStruct> *node = Unknown_BDAAD8.Head(); node != NULL; node = node->Next()) {\n" + (BODY % 'Unknown_BDAAD8').replace('MessageHandlerStruct *entry = ', 'entry = ') + "\t}\n}\n",
	'cond_data': SIG + "\tfor (SLNode<MessageHandlerStruct> *node = Unknown_BDAAD8.Head(); node != NULL; node = node->Next()) {\n\t\tif (node->Data()->Message == message && node->Data()->Handler == handler) {\n\t\t\tMessageHandlerStruct *entry = node->Data();\n\t\t\tUnknown_BDAAD8.Remove(entry);\n\t\t\tdelete entry;\n\t\t\treturn;\n\t\t}\n\t}\n}\n",
	'remove_data': SIG + "\tfor (SLNode<MessageHandlerStruct> *node = Unknown_BDAAD8.Head(); node != NULL; node = node->Next()) {\n\t\tif (node->Data()->Message == message && node->Data()->Handler == handler) {\n\t\t\tMessageHandlerStruct *entry = node->Data();\n\t\t\tUnknown_BDAAD8.Remove(node->Data());\n\t\t\tdelete entry;\n\t\t\treturn;\n\t\t}\n\t}\n}\n",
}
