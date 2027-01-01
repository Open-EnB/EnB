// Earth & Beyond client (reconstruction): app\Client\client_lego_root.cpp. Notes at the end of the file.
#include "client_lego_root.h"
#include "co.h"
#include "shared/auxdata/aux_lego.h"
#include "../shared/auxdata/auxdata.h"
// The assert text !AuxData->Is_Valid() calls DeltaItem::Is_Valid(), delta.h's inline member (with Is_Changed)
// (this line kept for the FAIL_IF line numbers below: it held a #define of Is_Valid() before the member)
// Get_Size() is DeltaContainer's member (delta.h), as the FAIL_IF text 0xB95290 names it









#include "unknown_7294d0.h"

#include "..\shared\auth_product.h"
// 0x731FA0 (cdecl, co.cpp's constructor): the object's lego root
RefCountPtr<ClientLegoRootClass> Create_Client_Lego_Root(ClientObjectClass *object)	// NAME 2 builder [object 2]; was Unknown_731FA0
{
	return(Create_NEW(new ClientLegoRootClass(*object)));
}








ClientLegoRootClass::ClientLegoRootClass(ClientObjectClass &client_object) :
	ClientLegoImplClass(LegoBoneNameClass(), 1),
	Object(&client_object),
	AuxData(NULL)
{
	G_ASSERT(client_object.AuxData);
	if (client_object.AuxData) {

		AuxData = ::Find<DeltaLegoClass>(client_object.AuxData, "Legos");
		if (AuxData) {
			unsigned int count = AuxData->Attachments.Get_Size();
			AttachmentIDs.resize(count);
		}
	}
}

ClientLegoRootClass::~ClientLegoRootClass(void)
{
	{
		std::vector<RefCountPtr<ClientLegoInterface> > legos;  // NAME 2 builder [legos 2]
		Detach_All(legos);
	}
	AuxData = NULL;
}

void ClientLegoRootClass::Process(void)
{
	if (AuxData && AuxData->Is_Changed()) {
		Process_Aux_Data();
	}
	ClientLegoImplClass::Process();
}

// 0x732690 (co.cpp's destructor): every lego off the root
void ClientLegoRootClass::Unknown_732690()
{
	std::vector<RefCountPtr<ClientLegoInterface> > legos;  // NAME 2 builder: holds detached legos
	ClientLegoImplClass::Detach_All(legos);
}

void ClientLegoRootClass::On_Radius_Changed(void)
{
	Object->Set_Radius(Get_Radius());
}void ClientLegoRootClass::Process_Aux_Data(void)
{
	FAIL_IF(!AuxData) return;
	FAIL_IF(!AuxData->Is_Valid()) return;
	if (AuxData->Scale.Is_Changed()) {
		Set_Scale(AuxData->Scale.Value);
	}
	if (AuxData->Attachments.Is_Changed()) {
		unsigned int count = AuxData->Attachments.Get_Size();
		for (unsigned int i = 0; i < count; i++) {
			if (AuxData->Attachments.Items[i]->Is_Changed()) {
				Update_Attachment(i);
			}
		}
		Object->Refresh_Model();
	}
}








// 0x732880: the early return on a null lego threads its test to the epilogue as the client; the client and the attachment's fields through their accessors (DZ 2026-12-06: the four dead max_size() reads went)
void ClientLegoRootClass::Update_Attachment(unsigned int aux_data_index)
{
	FAIL_IF(!AuxData) return;
	FAIL_IF(aux_data_index >= AuxData->Attachments.Get_Size()) return;
	bool create = false;
	bool data_changed = false;
	DeltaAttachmentClass *attachment = (DeltaAttachmentClass *)AuxData->Attachments.Items[aux_data_index];	// NAME 2 builder
	LegoBoneNameClass &id = AttachmentIDs[aux_data_index];  // NAME 1 neutral
	RefCountPtr<ClientLegoInterface> lego;  // NAME 2 builder [lego 2]



















	if (attachment->BoneName.Is_Changed()) {
		LegoBoneNameClass old_id(id);  // NAME 2 builder
		if (!old_id.Is_Empty()) {
			Remove(old_id);
		}
		LegoBoneNameClass new_id(std::string(attachment->BoneName.Get()));  // NAME 2 builder
		id = new_id;
		create = true;
	} else if (attachment->Type.Is_Changed()) {
		if (!id.Is_Empty()) {
			Remove(id);
		}
		create = true;
	} else if (attachment->Assets.Is_Changed()) {
		lego = Find(id);
		if (lego) {
			ClientClass *client = Object->Get_Client();	// NAME 2 builder
			FAIL_IF(!client) return;
			LegoModelInfoStruct model = Unknown_729770(client, attachment->Assets.Get_Value(), Get_Scale());	// NAME 2 builder
			if (!model.Model || model.AssetId < 0) {
				Remove(id);
				return;
			}
			lego->Set_Render_Object(model.AssetId, model.Model);
		} else {
			create = true;
		}
	}
	if (attachment->Data.Is_Changed()) {
		data_changed = true;
	}
	if (create) {
		ClientClass *client = Object->Get_Client();	// NAME 2 builder










		G_ASSERT(client);
		if (client) {
			lego = Unknown_7294D0(id, attachment->Type.Get_Value(), attachment->Assets.Get_Value(), client, Get_Scale());
			if (!lego) {
				return;
			}
			Add(lego);
			data_changed = true;
		}
	} else {
		lego = Find(id);
	}
	if (!lego) {
		return;
	}
	if (data_changed) {




		std::string data(attachment->Data.Get());
		lego->Unknown_3C(data);
	}
}

/*
** Reconstruction notes (WE8, 2026-11-07)
**
** The object: client 0x731FA0-0x7333B0 (asserts on lines 39-174, D25): 0x731FA0 (the root's maker), the
** constructor 0x732030, the destructor 0x7324F0 (scalar deleting 0x7324C0), Unknown_1C 0x732650, 0x732690,
** Notify_Parent 0x732750, Update 0x732790, Update_Attachment 0x732880, then the instances: RefCountPtr's
** Create_NEW 0x732FB0, the identifier vector's size 0x732FE0, erase 0x733020, uninitialized_copy 0x733090,
** uninitialized_fill_n 0x7330E0, fill 0x733120, copy_backward 0x733160.
** The vtable 0xB030A0 is ClientLegoImplClass's 0xB02F1C but for the destructor, +0x1C and +0x48 (Notify_Parent).
** co.h's +0xB4 member (UnknownB4) is a ClientLegoRootClass: 0x731FA0 returns it and
** 0x732690 is its member.
*/
