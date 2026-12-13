// MIDL 5.01's gamedispatch_i.c for gamedispatch.idl, compiled as C++ after its header (as an ATL project includes it): PLACEMENT: provisional (D137): C++ by the object's place and linkage; the client's build of it is not shown
// the header's EXTERN_C declarations give the const GUIDs below external linkage.
#include "gamedispatch.h"

/* this file contains the actual definitions of */
/* the IIDs and CLSIDs */

/* link this file in with the server and any clients */


/* File created by MIDL compiler version 5.01.0164 */
/* at Sat Dec 12 22:25:55 2026
 */
/* Compiler settings for gamedispatch.idl:
    Os (OptLev=s), W1, Zp8, env=Win32, ms_ext, c_ext
    error checks: allocation ref bounds_check enum stub_data 
*/
//@@MIDL_FILE_HEADING(  )
#ifdef __cplusplus
extern "C"{
#endif 


#ifndef __IID_DEFINED__
#define __IID_DEFINED__

typedef struct _IID	// NAME 2 gen: MIDL-generated from gamedispatch.idl
{
    unsigned long x;	// NAME 2 gen: MIDL-generated from gamedispatch.idl
    unsigned short s1;	// NAME 2 gen: MIDL-generated from gamedispatch.idl
    unsigned short s2;	// NAME 2 gen: MIDL-generated from gamedispatch.idl
    unsigned char  c[8];	// NAME 2 gen: MIDL-generated from gamedispatch.idl
} IID;

#endif // __IID_DEFINED__

#ifndef CLSID_DEFINED
#define CLSID_DEFINED
typedef IID CLSID;	// NAME 2 gen: MIDL-generated from gamedispatch.idl
#endif // CLSID_DEFINED

const IID LIBID_GAMEDISPATCHLib = {0xB361E6D5,0xFC4E,0x4F45,{0x88,0x76,0x11,0x48,0x31,0xD8,0x8D,0x51}};	// NAME 5 string: client TYPELIB 1 (MIDL-generated)


const IID IID_IGameDispatch = {0x12FE6B61,0x2669,0x4F9B,{0xA8,0x6C,0xBD,0xF0,0x27,0xB6,0xC8,0x22}};	// NAME 5 string: client TYPELIB 1 (MIDL-generated)


#ifdef __cplusplus
}
#endif

