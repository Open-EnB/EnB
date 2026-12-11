/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**	Modified for the Earth & Beyond client reconstruction: each change is recorded at the end of this file.
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

/****************************************************************************\
*        C O N F I D E N T I A L --- W E S T W O O D   S T U D I O S         *
******************************************************************************
Project Name: Carpenter  (The RedAlert ladder creator)
File Name   : main.cpp
Author      : Neal Kettler
Start Date  : June 1, 1997
Last Update : June 17, 1997  
\****************************************************************************/

#ifndef WSTRING_HEADER
#define WSTRING_HEADER

#include <stdio.h>
#include <stdlib.h>
#include "wstypes.h"

class Wstring
{
 public: 
           Wstring();
           Wstring(IN Wstring &other);
           Wstring(IN char *string);
          ~Wstring();

   void    clear(void);

   bit8    cat(IN char *string);
   bit8    cat(uint32 size,IN char *string);
   bit8    cat(IN Wstring &string);

   void    cellCopy(OUT char *dest, uint32 len);
   char    remove(sint32 pos, sint32 count);
   bit8    removeChar(char c);
   void    removeSpaces(void);
   char   *get(void) RO;
   char   *Unknown_8B6FE0(void) RO;  // E&B: 0x8B6FE0, get(void)'s body again; no caller  // NAME 1: neutral
   char    get(uint32 index) RO;
   uint32  length(void) RO;
   bit8    insert(char c, uint32 pos);
   bit8    insert(char *instring, uint32 pos);
   bit8    beautifyNumber();
   bit8    replace(IN char *replaceThis,IN char *withThis);
   bit8    replace(IN char replaceThis,IN char withThis);  // E&B: 0x8B7520  // NAME 3: replace's overload for one character
   char    set(IN char *str);
   bit8    set(IN Wstring &other);  // E&B: 0x8B7640  // NAME 3: set's overload for a Wstring
   void    assign(IN char *str);  // E&B: 0x8B7730, set without a result  // NAME 5: thunk order probable, binary.md 5.11
   void    assign(IN Wstring &other);  // E&B: 0x8B7800, set without a result  // NAME 5: thunk order probable, binary.md 5.11
   char    set(uint32 size,IN char *str);
   bit8    set(char c, uint32 index);
   char    setFormatted(IN char *str, ...);		// Added by Joe Howes
   void    setSize(sint32 bytes);  // create an empty string
   void    toLower(void);
   void    toUpper(void);
   bit8    truncate(uint32 len);
   bit8    truncate(char c);  // trunc after char c
   sint32  getToken(int offset,char *delim,Wstring &out) RO;
   sint32  getLine(int offset, Wstring &out);
   void    strgrow(int length);

   bit8    operator==(IN char *other) RO;
   bit8    operator==(IN Wstring &other) RO;
   bit8    operator!=(IN char *other) RO;
   bit8    operator!=(IN Wstring &other) RO;

   Wstring  &operator=(IN char *other);
   Wstring  &operator=(IN Wstring &other);
   Wstring  &operator+=(IN char *other);
   Wstring  &operator+=(IN Wstring &other);
   Wstring   operator+(IN char *other);
   Wstring   operator+(IN Wstring &other);

   bool operator<(IN Wstring &other) RO;

 private:
   char    *str;      // Pointer to allocated string.
   int      strsize;  // allocated data length
};

#endif

// Earth & Beyond client (reconstruction): changes to Zero Hour's wstring.h (frozen 2026-11-07 from importer.py)
// EnB: class Wstring (line 61 at the freeze): E&B's replace(char, char) 0x8B7520
// EnB: class Wstring (line 63 at the freeze): E&B's three after set(char *) 0x8B7570: set(Wstring &) 0x8B7640 and two
//       with no result, 0x8B7730 / 0x8B7800
// EnB: class Wstring (line 54 at the freeze): E&B's Unknown_8B6FE0 (0x8B6FE0, get(void)'s body again)
