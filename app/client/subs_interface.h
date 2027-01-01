// Earth & Beyond client (reconstruction): app\client\subs_interface.h. PROVISIONAL file name (D137):
// SubsInterfaceClass split out so Sub14CImplClass (unknown_7dfed0.h) completes before it (ui_registration 0x5F0680).
#ifndef SUBS_INTERFACE_H  // NAME 1 [subs_interface.h]: PROVISIONAL (D137)
#define SUBS_INTERFACE_H

#include "unknown_7cef30.h"

// What the interface holds at +0x1AC (the function-static 0xBDA960: 0x5FB9F0 / 0x600000 ask it for the reply)
class SubsInterfaceClass  // NAME 3 agree qwen+sonnet; was RegistrationUnknown1ACClass: neutral (D10)
{
public:
	static SubsInterfaceClass *Get_Instance() { static SubsInterfaceClass instance; return(&instance); }  // NAME 2 builder [Get_Instance 2, instance 2]: the one object, 0xBDA960 (atexit destructor 0x5F0660)
	SubsInterfaceClass() : Unknown04(0) {}  // NAME 1: ctor
	virtual ~SubsInterfaceClass() { Unknown_7CF190(); }  // NAME 1: 0x5F0680; the atexit 0x5F0660
	static void Unknown_7CF190();  // NAME 1: 0x7CF190 (clears its globals; the constructor's and 0x5F1660's)
	static void Initialize(Sub14CClass *a, const char *url, const char *page, const char *version, RegistrationCallbackClass *callback);  // NAME 3 agree qwen+sonnet [a 1 neutral, url 1 neutral, page 1 neutral, version 1 neutral, callback 1 neutral]; was Unknown_7CEF30: the [Connection] keys
	RegistrationErrorStruct Unknown_7D1AC0();  // NAME 1: 0x7D1AC0 (the reply's '/status', '/message', '/url')
	void Read_Account_Info(RegistrationUnknown3C4Struct *info, const char *path, int index);  // NAME 3 agree qwen+sonnet [info 1, path 1, index 1]; was Unknown_7CF3E0
	RegistrationUnknown3C4Struct Unknown_7D21C0();  // NAME 1: 0x7D21C0 (the 'get-acctinfo' reply and its alt names; 0x600000; copy constructor 0x7D2690)
	void Read_Billing_Info(RegistrationUnknown478Struct *info, const char *path, int index);  // NAME 3 agree qwen+sonnet [info 1, path 1, index 1]; was Unknown_7CF880
	RegistrationUnknown478Struct Unknown_7D28B0();  // NAME 1: 0x7D28B0 (the 'get-billing-info' reply; 0x600000)
	bool Update_Billing_Info(const char *a, const char *b, RegistrationUnknown478Struct *info, bool d, RegistrationCallbackClass *callback);  // NAME 3 agree qwen+sonnet [a 1, b 1, info 1, d 1, callback 2]; was Unknown_7D6180
	void Read_Pricing_Selection(RegistrationUnknown578Struct *entry, const char *path, int index);  // NAME 3 agree qwen+sonnet [entry 1 neutral, path 1 neutral, index 1 neutral]; was Unknown_7CFEA0: what they are
	void Read_Bundle(SubsBundleStruct *bundle, const char *path, int index);  // NAME 3 agree qwen+sonnet [bundle 1, path 1, index 1]; was Unknown_7D0350
	void Read_Game_Feature(SubsGameFeatureStruct *feature, const char *path, int index);  // NAME 3 agree qwen+sonnet [feature 1, path 1, index 1]; was Unknown_7D0610
	void Read_Coupon(SubsCouponStruct *coupon, const char *path, int index);  // NAME 3 agree qwen+sonnet [coupon 1, path 1, index 1]; was Unknown_7D0930
	void Read_Pricing_Option(SubsPricingOptionStruct *option, const char *path, int index);  // NAME 3 agree qwen+sonnet [option 1, path 1, index 1]; was Unknown_7D0BE0
	void Read_Credit_Card_Type(RegistrationUnknown5A8Struct *entry, const char *path, int index);  // NAME 3 agree qwen+sonnet [entry 1, path 1, index 1]; was Unknown_7D18A0
	void Read_Login_Reply(SubsLoginStruct *login, const char *path, int index);  // NAME 3 agree qwen+sonnet [login 1, path 1, index 1]; was Unknown_7D1620
	SubsLoginStruct Get_Login_Reply();  // NAME 3 agree qwen+sonnet; was Unknown_7D3000
	SubsPayingStruct Unknown_7D33D0();  // NAME 1: 0x7D33D0 (the 'is-paying-subscriber-reply'; no callers)
	void Read_Subscription_Info(RegistrationUnknown568Struct *info, const char *path, int index);  // NAME 3 agree qwen+sonnet [info 1 neutral, path 1, index 1]; was Unknown_7D1060
	std::vector<RegistrationUnknown578Struct> Unknown_7D3570();  // NAME 1: 0x7D3570 (0x5FA0B0, 0x5FA5F0, 0x600000)
	std::vector<SubsBundleStruct> Unknown_7D3960();  // NAME 1: 0x7D3960 (the 'bundle' lists; no callers)
	std::vector<RegistrationUnknown568Struct> Unknown_7D3CC0();  // NAME 1: 0x7D3CC0 (the 'subscription-info' list; 0x600000)
	std::vector<RegistrationUnknown5A8Struct> Unknown_7D4530();  // NAME 1: 0x7D4530 (the 'credit-card' types; 0x600000)
	bool Unknown_7D47F0(const char *a, const char *b, const char *c, RegistrationCallbackClass *callback);  // NAME 1 neutral [a 1, b 1, c 1, callback 2]
	bool Unknown_7D5CE0(const char *a, const char *b, RegistrationCallbackClass *callback);  // NAME 1 neutral [a 1, b 1, callback 2]
	bool Change_Password(const char *a, const char *b, const char *c, bool d, RegistrationCallbackClass *callback);  // NAME 3 agree qwen+sonnet [a 1, b 1, c 1, d 1, callback 2]; was Unknown_7D6A60
	bool Send_Password(const char *a, RegistrationCallbackClass *callback);  // NAME 3 agree qwen+sonnet [a 1, callback 2]; was Unknown_7D6FE0
	bool Send_Screenname(const char *a, RegistrationCallbackClass *callback);  // NAME 3 agree qwen+sonnet [a 1, callback 2]; was Unknown_7D7480
	bool Auth_AOL_Screen_Name(const char *a, const char *b, RegistrationCallbackClass *callback);  // NAME 3 agree qwen+sonnet [a 1, b 1, callback 2]; was Unknown_7D7920
	bool Login(const char *a, const char *b, const char *c, RegistrationCallbackClass *callback);  // NAME 3 agree qwen+sonnet [a 1, b 1, c 1, callback 2]; was Unknown_7D7E10
	bool Is_Paying_Subscriber(const char *a, const char *b, const char *c, RegistrationCallbackClass *callback);  // NAME 3 agree qwen+sonnet [a 1, b 1, c 1, callback 2]; was Unknown_7D8380
	bool Get_Pricing_Selection(const char *a, RegistrationCallbackClass *callback);  // NAME 3 agree qwen+sonnet [a 1, callback 2]; was Unknown_7D88C0
	bool Get_Pricing_Selections_By_Bundle(const char *a, const char *b, const char *c, RegistrationCallbackClass *callback);  // NAME 3 agree qwen+sonnet [a 1, b 1, c 1, callback 2]; was Unknown_7D8D60
	bool Get_Pricing_Selections_By_Code(const char *a, const char *b, RegistrationCallbackClass *callback);  // NAME 3 agree qwen+sonnet [a 1, b 1, callback 2]; was Unknown_7D92A0
	bool Unknown_7D9E20(const char *a, RegistrationCallbackClass *callback);  // NAME 1 neutral [a 1, callback 2]
	bool Unknown_7DA2C0(const char *a, RegistrationCallbackClass *callback);  // NAME 1 neutral [a 1, callback 2]
	bool Unknown_7DA760(const char *a, const char *b, const char *c, const char *d, RegistrationCallbackClass *callback);  // NAME 1 neutral [a 1, b 1, c 1, d 1, callback 2]
	bool Suspend_Entitlement(const char *a, const char *b, const char *c, bool d, RegistrationCallbackClass *callback);  // NAME 3 agree qwen+sonnet [a 1, b 1, c 1, d 1, callback 2]; was Unknown_7DAD50
	bool Unknown_7DB2D0(const char *a, const char *b, const char *c, bool d, RegistrationCallbackClass *callback);  // NAME 1 neutral [a 1, b 1, c 1, d 1, callback 2]
	bool Unknown_7DB850(const char *a, const char *b, const char *c, RegistrationCallbackClass *callback);  // NAME 1 neutral [a 1, b 1, c 1, callback 2]: neutral (the keys they fill)
	bool Unknown_7D4E30(const char *a, const char *b, RegistrationUnknown3C4Struct *info, const char *c, bool d, int e, RegistrationCallbackClass *callback);  // NAME 1 neutral [a 1, b 1, info 1, c 1, d 1, e 1, callback 2]: neutral
	bool Unknown_7D5600(const char *a, const char *b, RegistrationUnknown3C4Struct *info, bool d, RegistrationCallbackClass *callback);  // NAME 1 neutral [a 1, b 1, info 1, d 1, callback 2]: neutral
	bool Apply_Pricing_Selection(const char *a, const char *b, const char *c, int payment_type, const char *code, const char *gt_pricing, const char *gt_code, bool send_email, RegistrationCallbackClass *callback);  // NAME 3 agree qwen+sonnet [a 1, b 1, c 1, payment_type 1, code 1, gt_pricing 1, gt_code 1, send_email 1, callback 2]; was Unknown_7D9790: the request keys they fill

	static std::string Url;		// 0xBE8AC0: Initialize's url; class static members by their guarded atexit destructors 0x7CED30 / 0x7CEDF0 / 0x7CEEB0 (guard 0xBE8AD0 bits 1, 2, 4)  // NAME 2 builder: Initialize's parameter
	static std::string Page;		// 0xBE8AB0: Initialize's page  // NAME 2 builder: Initialize's parameter
	static std::string Version;	// 0xBE8AA0: Initialize's version  // NAME 2 builder: Initialize's parameter

	char Unknown04;  // NAME 1: unused state byte
};

#endif // SUBS_INTERFACE_H
