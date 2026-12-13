/* this ALWAYS GENERATED file contains the definitions for the interfaces */


/* File created by MIDL compiler version 5.01.0164 */
/* at Mon Dec 07 14:00:21 2026
 */
/* Compiler settings for gamedispatch.idl:
    Os (OptLev=s), W1, Zp8, env=Win32, ms_ext, c_ext
    error checks: allocation ref bounds_check enum stub_data 
*/
//@@MIDL_FILE_HEADING(  )


/* verify that the <rpcndr.h> version is high enough to compile this file*/
#ifndef __REQUIRED_RPCNDR_H_VERSION__
#define __REQUIRED_RPCNDR_H_VERSION__ 440
#endif

#include "rpc.h"
#include "rpcndr.h"

#ifndef __RPCNDR_H_VERSION__
#error this stub requires an updated version of <rpcndr.h>
#endif // __RPCNDR_H_VERSION__

#ifndef COM_NO_WINDOWS_H
#include "windows.h"
#include "ole2.h"
#endif /*COM_NO_WINDOWS_H*/

#ifndef __gamedispatch_h__
#define __gamedispatch_h__

#ifdef __cplusplus
extern "C"{
#endif 

/* Forward Declarations */ 

#ifndef __IGameDispatch_FWD_DEFINED__
#define __IGameDispatch_FWD_DEFINED__
typedef interface IGameDispatch IGameDispatch;	// NAME 5 string: client TYPELIB 1 (MIDL-generated)
#endif 	/* __IGameDispatch_FWD_DEFINED__ */


#ifndef __IGameDispatch_FWD_DEFINED__
#define __IGameDispatch_FWD_DEFINED__
typedef interface IGameDispatch IGameDispatch;	// NAME 5 string: client TYPELIB 1 (MIDL-generated)
#endif 	/* __IGameDispatch_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"
#include "ocidl.h"

void __RPC_FAR * __RPC_USER MIDL_user_allocate(size_t);	// NAME 2 gen: MIDL-generated from gamedispatch.idl
void __RPC_USER MIDL_user_free( void __RPC_FAR * ); 	// NAME 2 gen: MIDL-generated from gamedispatch.idl

/* interface __MIDL_itf_gamedispatch_0000 */
/* [local] */ 




extern RPC_IF_HANDLE __MIDL_itf_gamedispatch_0000_v0_0_c_ifspec;	// NAME 2 gen: MIDL-generated from gamedispatch.idl
extern RPC_IF_HANDLE __MIDL_itf_gamedispatch_0000_v0_0_s_ifspec;	// NAME 2 gen: MIDL-generated from gamedispatch.idl


#ifndef __GAMEDISPATCHLib_LIBRARY_DEFINED__
#define __GAMEDISPATCHLib_LIBRARY_DEFINED__

/* library GAMEDISPATCHLib */
/* [helpstring][version][uuid] */ 



EXTERN_C const IID LIBID_GAMEDISPATCHLib;	// NAME 5 string: client TYPELIB 1 (MIDL-generated)
#endif /* __GAMEDISPATCHLib_LIBRARY_DEFINED__ */


#ifndef __IGameDispatch_INTERFACE_DEFINED__
#define __IGameDispatch_INTERFACE_DEFINED__

/* interface IGameDispatch */
/* [unique][helpstring][dual][uuid][object] */ 


EXTERN_C const IID IID_IGameDispatch;	// NAME 5 string: client TYPELIB 1 (MIDL-generated)

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("12FE6B61-2669-4F9B-A86C-BDF027B6C822")	// NAME 5 string [IGameDispatch 5 string, get_AudioInfo 5 string, pVal 5 string]: client TYPELIB 1
    IGameDispatch : public IUnknown
    {
    public:
        virtual /* [helpstring][propget] */ HRESULT STDMETHODCALLTYPE get_AudioInfo( 
            /* [retval][out] */ BSTR __RPC_FAR *pVal) = 0;
        
    };
    
#else 	/* C style interface */

    typedef struct IGameDispatchVtbl	// NAME 2 gen: MIDL-generated from gamedispatch.idl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *QueryInterface )( IGameDispatch __RPC_FAR * This, REFIID riid, void __RPC_FAR *__RPC_FAR *ppvObject);	// NAME 2 gen [QueryInterface 2 gen, riid 2 gen, ppvObject 2 gen]: MIDL-generated
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *AddRef )( IGameDispatch __RPC_FAR * This);	// NAME 2 gen [AddRef 2 gen]: MIDL-generated
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *Release )( IGameDispatch __RPC_FAR * This);	// NAME 2 gen [Release 2 gen]: MIDL-generated
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *get_AudioInfo )( IGameDispatch __RPC_FAR * This, BSTR __RPC_FAR *pVal);	// NAME 5 string [get_AudioInfo 5 string, pVal 5 string]: client TYPELIB 1
        
        END_INTERFACE
    } IGameDispatchVtbl;

    interface IGameDispatch
    {
        CONST_VTBL struct IGameDispatchVtbl __RPC_FAR *lpVtbl;
    };

    

#ifdef COBJMACROS


#define IGameDispatch_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define IGameDispatch_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define IGameDispatch_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define IGameDispatch_get_AudioInfo(This,pVal)	\
    (This)->lpVtbl -> get_AudioInfo(This,pVal)

#endif /* COBJMACROS */


#endif 	/* C style interface */



/* [helpstring][propget] */ HRESULT STDMETHODCALLTYPE IGameDispatch_get_AudioInfo_Proxy( IGameDispatch __RPC_FAR * This, BSTR __RPC_FAR *pVal );	// NAME 2 gen [This 2 gen, pVal 5 string]: MIDL-generated


void __RPC_STUB IGameDispatch_get_AudioInfo_Stub( IRpcStubBuffer *This, IRpcChannelBuffer *_pRpcChannelBuffer, PRPC_MESSAGE _pRpcMessage, DWORD *_pdwStubPhase );	// NAME 2 gen [This 2 gen, _pRpcChannelBuffer 2 gen, _pRpcMessage 2 gen, _pdwStubPhase 2 gen]: MIDL-generated



#endif 	/* __IGameDispatch_INTERFACE_DEFINED__ */


/* Additional Prototypes for ALL interfaces */

unsigned long             __RPC_USER  BSTR_UserSize(     unsigned long __RPC_FAR *, unsigned long            , BSTR __RPC_FAR * ); 	// NAME 2 gen: MIDL-generated
unsigned char __RPC_FAR * __RPC_USER  BSTR_UserMarshal(  unsigned long __RPC_FAR *, unsigned char __RPC_FAR *, BSTR __RPC_FAR * ); 	// NAME 2 gen: MIDL-generated
unsigned char __RPC_FAR * __RPC_USER  BSTR_UserUnmarshal(unsigned long __RPC_FAR *, unsigned char __RPC_FAR *, BSTR __RPC_FAR * ); 	// NAME 2 gen: MIDL-generated
void                      __RPC_USER  BSTR_UserFree(     unsigned long __RPC_FAR *, BSTR __RPC_FAR * ); 	// NAME 2 gen: MIDL-generated

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif
