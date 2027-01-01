// Earth & Beyond client (reconstruction)
/*
**	This file is a reconstruction from the retail client.exe (SHA-256 249f8524...51c4).
**	Original location: e:\build\beta\G\app\client\nav_list_builder.h (name assumed from nav_list_builder.cpp, the
**	client's __FILE__ 0xB9EE4C). The search's node type is the .cpp's own.
*/

#if defined(_MSC_VER)
#pragma once
#endif

#ifndef __NAV_LIST_BUILDER_H  // NAME 2 d24 [nav_list_builder.h]: header name assumed from the client's nav_list_builder.cpp
#define __NAV_LIST_BUILDER_H

#include "..\common\unknown_navlist.h"

class SpaceClientClass;
class ClientObjectClass;
struct NavNodeStruct;

// nav_list_builder.cpp's list (0x20 bytes): a navigation list that the builder fills
class NavigationListBuilder : public NavigationListClass  // NAME 5 thunk confirmed
{
public:
	NavigationListBuilder(SpaceClientClass *client);					// 0x7B7BF0  // NAME 2 [client]: what it stores
	virtual ~NavigationListBuilder();							// +0x00 0x7B7C30 (0x7B7C60)
	virtual void Clear();									// +0x04 0x7B81E0
	bool Unknown_7B7C80(ClientObjectClass *from, ClientObjectClass *to);	// 0x7B7C80  // NAME 1 [from, to]: FAIL_IF '!from'
	bool Build_Path(float range, ClientObjectClass *co_from, ClientObjectClass *to);	// 0x7B7EF0: the path by the search  // NAME 5 thunk probable [range 1, to 1, co_from 2]: neutral; co_from: the FAIL_IF
	private: void Build_Nodes(std::vector<NavNodeStruct *> &nav_points, ClientObjectClass *from, float range, ClientObjectClass *dest); public:	// 0x7B8210  // NAME 5 thunk probable [nav_points 5 assert, from 5 assert, dest 5 assert, range 2]: private; the FAIL_IFs'
	void Link_Nodes(std::vector<NavNodeStruct *> &nav_points, float range1, float range2);	// 0x7B8510 (ecx unused)  // NAME 2 [Link_Nodes, range1, range2]: what it does
	bool Find_Path(std::vector<NavNodeStruct *> &nav_points, std::vector<NavNodeStruct *> &result);	// 0x7B8880 (ecx unused)  // NAME 3 agree qwen+sonnet: what it does
	void Add_Path(std::vector<NavNodeStruct *> &path);	// 0x7B8BF0 (inlined in 0x7B7EF0; no caller)  // NAME 2 [Add_Path, path]: what it does
	private: void Delete_Nodes(std::vector<NavNodeStruct *> &nav_points); public:	// 0x7B8E40 (inlined in 0x7B7EF0; no caller)  // NAME 5 thunk probable [nav_points 5 assert]: private; the FAIL_IFs'

	SpaceClientClass *Client;										// +0x18  // NAME 5 assert: nav_list_builder.cpp l.276
	int Unknown1C;											// +0x1C (0x7B81E0 counts in it)
};

#endif //__NAV_LIST_BUILDER_H
