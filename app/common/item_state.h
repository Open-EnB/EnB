/*
**	item_state.h: the item state enum's text converters (item_state.cpp). Reconstructed (D23).
*/

#ifndef ITEM_STATE_H
#define ITEM_STATE_H

// NAME 5: the client's Get_Type_Name string 'ItemStateEnum' (KVPair vtable 0xB019F4, 0x707FF0 inline), leaf vtable 0xB017EC
enum ItemStateEnum	// vtable 0xB017EC, 4 bytes (its one declaration: aux_roots_types.h includes this header); the values are the cases of 0x842A60
{
	ITEM_STATE_NONE = 0,	// NAME 2 builder: 'No State'
	ITEM_STATE_ON = 1,	// NAME 2 builder: '%s is on.'
	ITEM_STATE_NO_PVP = 2,	// NAME 2 builder: item_state_no_pvp.wav
	ITEM_STATE_DESTROYED = 4,	// NAME 2 builder: item_state_destroyed.wav
	ITEM_STATE_NO_AMMO = 8,	// NAME 2 builder: item_state_no_ammo.wav
	ITEM_STATE_NO_TARGET = 0x10,	// NAME 2 builder: item_state_no_target.wav
	ITEM_STATE_INVALID_TARGET = 0x20,	// NAME 2 builder: 'Invalid target for %s.'
	ITEM_STATE_AMMO_EXPLOSION = 0x40,	// NAME 2 builder: item_state_ammo_explosion.wav
	ITEM_STATE_INSUFFICIENT_ENERGY = 0x80,	// NAME 2 builder: item_state_insufficient_energy.wav
	ITEM_STATE_MISFIRE = 0x100,	// NAME 2 builder: item_state_misfire.wav
	ITEM_STATE_INSTALLING = 0x200,	// NAME 2 builder: '%s is being installed.'
	ITEM_STATE_NOT_READY = 0x400,	// NAME 2 builder: item_state_not_ready.wav
	ITEM_STATE_OUT_OF_RANGE = 0x800,	// NAME 2 builder: item_state_out_of_range.wav
	ITEM_STATE_OUT_OF_FIRING_ARC = 0x1000,	// NAME 2 builder: item_state_out_of_firing_arc.wav
	ITEM_STATE_AUTOFIRE = 0x2000	// NAME 2 builder: 'Autofire Enabled'
};

bool String_To_Value(const char *text, ItemStateEnum *value);	// 0x842930
char *Value_To_String(char *buf, int size, ItemStateEnum value);	// 0x842970

#endif
