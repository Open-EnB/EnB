#include "client_item_property_special_profession_requirement.h"
#include "..\sclient.h"
#include "..\..\shared\auxdata\aux_skill.h"
#include "shared/auxdata/auxdata.h"
#include "..\..\shared\auth_product.h"
// (the set-field find by an AuxDataName: auxdata.h's Find_Valid; BD3, was this file's copy Unknown_Find_Valid)
























RefCountPtr<ClientItemProfessionRequirementProperty> ClientItemProfessionRequirementProperty::Create(SpaceClientClass *space_client, int professions)  // NAME 2 builder [space_client 2, professions 1 neutral]: what they hold
{
	std::string label;
	std::string tooltip;
	switch (professions & 7) {
		case 0:
			G_ASSERT(0);
			return(RefCountPtr<ClientItemProfessionRequirementProperty>());
		case 2:
			label = "Trader Restricted";
			tooltip = "May not be used by Tradesmen.";
			break;
		case 1:
			label = "Warriors Restricted";
			tooltip = "May not be used by Warriors.";
			break;
		case 4:
			label = "Explorers Restricted";
			tooltip = "May not be used by Explorers.";
			break;
		case 3:
			label = "Explorers Only";
			tooltip = "May only be used by Explorers.";
			break;
		case 6:
			label = "Warriors Only";
			tooltip = "May only be used by Warriors.";
			break;
		case 5:
			label = "Tradesmen Only";
			tooltip = "May only be used by Tradesmen.";
			break;
		default:
			label = "Profession Restricted";
			tooltip = "Players cannot use.";
			break;
	}
	return(Create_NEW(new ClientItemProfessionRequirementProperty(space_client, 4, professions, label, tooltip)));
}

ClientItemProfessionRequirementProperty::ClientItemProfessionRequirementProperty(SpaceClientClass *space_client, int sort_order, int professions, const std::string &label, const std::string &tooltip) :
	ClientItemSpecialProperty(sort_order, tooltip, 0, 1),
	SpaceClient(space_client),
	Label(label),
	Professions(professions)
{
}

ClientItemProfessionRequirementProperty::~ClientItemProfessionRequirementProperty()  // NAME 5 thunk confirmed: the class, name-bounties-tried.tsv
{
}

std::vector<ClientItemPropertySpecialLineStruct> ClientItemProfessionRequirementProperty::Get_Lines()  // NAME 2 builder: what it does
{
	std::vector<ClientItemPropertySpecialLineStruct> lines;
	lines.push_back(ClientItemPropertySpecialLineStruct(Label, false));
	return(lines);
}













// 0x52D900
bool ClientItemProfessionRequirementProperty::Is_Usable()  // NAME 2 builder: what it does
{
	AuxDataClass *aux_data = (AuxDataClass *)SpaceClient->AuxData;	// NAME 2 builder
	FAIL_IF(!aux_data) return(false);

	const DeltaTemplate<ProfessionType> *profession_aux_data = Find_Valid<DeltaTemplate<ProfessionType> >(aux_data, "RPGInfo.Profession");	// NAME 2 builder
	FAIL_IF(!profession_aux_data) return(false);
	if (Professions & (1 << profession_aux_data->Value)) { return(false); } return(true);
}

/*
**	Reconstruction notes (RECONSTRUCTED): the client's 0x52CF90-0x52DB5F (__FILE__ 0xB780B4,
**	'e:\build\beta\G\app\Client\item\client_item_property_special_profession_requirement.cpp'), a profession
**	requirement as a special property (table 0xAEDFAC, 0x3C bytes): Create 0x52CF90 (the constructor inlined into
**	it; G_ASSERT(0) at line 37 for no profession), the constructor 0x52D490, the destructors 0x52D690 / 0x52D660,
**	the table's slots 0x52D700 (Get_Lines: the label alone, not bold) and 0x52D900 (Is_Usable: FAIL_IFs at lines
**	106 and 109; false when the player's RPGInfo.Profession is one of Professions' bits),
**	Create_NEW<ClientItemProfessionRequirementProperty> 0x52D9F0, then <string>'s and permstr.h's
**	guarded statics. The bits: 1 warriors, 2 tradesmen, 4 explorers (the labels); the cases sit in the client's
**	order.
*/
