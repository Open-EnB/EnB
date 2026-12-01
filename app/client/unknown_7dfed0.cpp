// Earth & Beyond client (reconstruction): app\client\unknown_7dfed0.cpp. PROVISIONAL file name (D137).
#include "unknown_7dfed0.h"
#include <stdlib.h>
#include <string>
void Sub14CImplClass::On_Complete()
{
	IUnknown *stream = Unknown18.Get_Stream();
	if (stream != NULL) {
		Unknown10->load(_variant_t(stream));
	}
	if (Callback != NULL) {
		Callback->On_Complete();
	}
	stream->Release();
}

void Sub14CImplClass::Unknown_5F00E0()
{
	if (Callback != NULL) {
		Callback->Unknown_5F00E0();
	}
}

void Sub14CImplClass::On_Error()
{
	if (Callback != NULL) {
		Callback->On_Error();
	}
}

void Sub14CImplClass::Slot1()
{
	CoInitialize(NULL);
	Unknown0C = Unknown10.CreateInstance(__uuidof(MSXML::DOMDocument));
	if (SUCCEEDED(Unknown0C)) {
		Unknown10->async = VARIANT_FALSE;
		Unknown10->validateOnParse = VARIANT_FALSE;
	}
}

void Sub14CImplClass::Slot2()
{
	Unknown10 = NULL;
	CoUninitialize();
}

std::string Sub14CImplClass::Slot3(const char *path, int index, const char *name)
{
	_bstr_t value("");
	MSXML::IXMLDOMNodeListPtr list = Unknown10->selectNodes(_bstr_t(path));
	if (list) {
		MSXML::IXMLDOMNodePtr node = list->Getitem(index);
		if (node) {
			if (name != NULL) {
				if (node->GetnodeType() == MSXML::NODE_ELEMENT) {
					MSXML::IXMLDOMNodePtr child = node->selectSingleNode(_bstr_t(name));
					if (child) {
						value = child->Gettext();
					}
				}
			} else {
				value = node->Gettext();
			}
		}
	}
	return std::string((const char *)value);
}

int Sub14CImplClass::Get_Int(const char *path, int index, const char *name)
{
	return atoi(Slot3(path, index, name).c_str());
}

float Sub14CImplClass::Get_Float(const char *path, int index, const char *name)
{
	return (float)atof(Slot3(path, index, name).c_str());
}

int Sub14CImplClass::Get_Node_Count(const char *path)
{
	MSXML::IXMLDOMNodeListPtr list = Unknown10->selectNodes(_bstr_t(path));
	int count = 0;
	if (list != NULL) {
		count = list->Getlength();
	}
	return count;
}

std::string Sub14CImplClass::Slot7(const char *path, const char *name, int index, const char *element)
{
	_bstr_t value("");
	MSXML::IXMLDOMNodeListPtr list = Unknown10->selectNodes(_bstr_t(path));
	if (list) {
		MSXML::IXMLDOMNodePtr node = list->Getitem(index);
		if (node) {
			if (element != NULL) {
				if (node->GetnodeType() == MSXML::NODE_ELEMENT) {
					MSXML::IXMLDOMNodePtr child = node->selectSingleNode(_bstr_t(element));
					if (child) {
						MSXML::IXMLDOMNamedNodeMapPtr attributes = child->Getattributes();
						MSXML::IXMLDOMNodePtr attribute = attributes->getNamedItem(_bstr_t(name));
						value = attribute->Gettext();
					}
				}
			} else {
				MSXML::IXMLDOMNamedNodeMapPtr attributes = node->Getattributes();
				MSXML::IXMLDOMNodePtr attribute = attributes->getNamedItem(_bstr_t(name));
				value = attribute->Gettext();
			}
		}
	}
	return std::string((const char *)value);
}

int Sub14CImplClass::Get_Attribute_Int(const char *path, const char *name, int index, const char *element)
{
	return atoi(Slot7(path, name, index, element).c_str());
}

bool Sub14CImplClass::Slot13(SubsRequestClass *request, RegistrationCallbackClass *callback)	// NAME 1 neutral [request 1, callback 2]: the header's
{
	Slot14();
	Callback = callback;
	Unknown18.Start_Request(1, request->Url.c_str(), request->Query.c_str(), request->Unknown04, this);
	return true;
}

std::string Sub14CImplClass::Slot15()
{
	_bstr_t xml;
	xml = Unknown10->Getxml();
	return std::string((const char *)xml);
}

std::string Sub14CImplClass::Get_Root_Element()
{
	std::string name = "";
	MSXML::IXMLDOMDocumentTypePtr type = Unknown10->Getdoctype();
	if (type != NULL) {
		name = (const char *)type->Getname();
	}
	return name;
}

int Sub14CImplClass::Slot9()
{
	MSXML::IXMLDOMParseError *error = NULL;
	long code = 0;
	if (!Unknown10->Getparsed()) {
		if (SUCCEEDED(Unknown10->get_parseError(&error)) && error != NULL) {
			if (FAILED(error->get_errorCode(&code))) {
				code = -1;
			}
			error->Release();
		}
	}
	return code;
}

void Sub14CImplClass::Slot14()
{
	_bstr_t empty("");
	Unknown10->loadXML(empty);
}

int Sub14CImplClass::Slot11()
{
	return Unknown18.Unknown38;
}

const char *Sub14CImplClass::Get_Status_Text(int arg)
{
	return Unknown18.Get_Status_Text(Unknown18.Unknown38);
}

/*
** Reconstruction notes (XR2, 2026-11-09)
**
** The registration screen's reader (ui_registration.h's Sub14CImplClass at +0x14C): MSXML's DOMDocument
** (CLSID 2933BF90, the IIDs 2933BF80 / 81 / 82 / 83 / 8B in .rdata 0xBA0F78-0xBA1008) through #import's smart pointers
** and wrappers: msxml.tlh / msxml.tli, VC6's #import output of msxml.dll (MSXML 2.0's type library, whole; D222),
** stand in for the client's #import: the client holds that library's CLSID and none of MSXML 3.0's. No __FILE__ or assert:
** the name is PROVISIONAL (D137), after its first function. Its out-of-line wrapper copies (0x7E04C0-0x7E1DF0: _bstr_t's
** reference counting, the selectNodes / selectSingleNode / Getitem / Gettext / Getattributes / getNamedItem /
** Getxml / Getdoctype / Getname / loadXML wrappers, _com_ptr_t's operator-> and destructors) come from those headers.
** The object goes on with the download callback at +0x18 (Sub14CUnknown18Class, 0x7E1E40-; not rebuilt here).
*/
