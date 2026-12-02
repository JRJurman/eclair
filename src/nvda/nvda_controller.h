

/* this ALWAYS GENERATED file contains the definitions for the interfaces */


 /* File created by MIDL compiler version 8.01.0628 */
/* at Mon Jan 18 22:14:07 2038
 */
/* Compiler settings for nvda_controller.idl, nvda_controller.acf:
    Oicf, W1, Zp8, env=Win64 (32b run), target_arch=AMD64 8.01.0628 
    protocol : dce , ms_ext, c_ext, robust
    error checks: allocation ref bounds_check enum stub_data 
    VC __declspec() decoration level: 
         __declspec(uuid()), __declspec(selectany), __declspec(novtable)
         DECLSPEC_UUID(), MIDL_INTERFACE()
*/
/* @@MIDL_FILE_HEADING(  ) */

#pragma warning( disable: 4049 )  /* more than 64k source lines */


/* verify that the <rpcndr.h> version is high enough to compile this file*/
#ifndef __REQUIRED_RPCNDR_H_VERSION__
#define __REQUIRED_RPCNDR_H_VERSION__ 475
#endif

#include "rpc.h"
#include "rpcndr.h"

#ifndef __RPCNDR_H_VERSION__
#error this stub requires an updated version of <rpcndr.h>
#endif /* __RPCNDR_H_VERSION__ */


#ifndef __nvda_controller_h__
#define __nvda_controller_h__

#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#ifndef DECLSPEC_XFGVIRT
#if defined(_CONTROL_FLOW_GUARD_XFG)
#define DECLSPEC_XFGVIRT(base, func) __declspec(xfg_virtual(base, func))
#else
#define DECLSPEC_XFGVIRT(base, func)
#endif
#endif

/* Forward Declarations */ 

#ifdef __cplusplus
extern "C"{
#endif 


#ifndef __NvdaController_INTERFACE_DEFINED__
#define __NvdaController_INTERFACE_DEFINED__

/* interface NvdaController */
/* [implicit_handle][version][uuid] */ 

/* client prototype */
/* [fault_status][comm_status] */ error_status_t __stdcall eclair_nvda_testIfRunning( void);
/* server prototype */
/* [fault_status][comm_status] */ error_status_t __stdcall testIfRunning( void);

/* client prototype */
/* [fault_status][comm_status] */ error_status_t __stdcall eclair_nvda_speakText( 
    /* [string][in] */ const wchar_t *text);
/* server prototype */
/* [fault_status][comm_status] */ error_status_t __stdcall speakText( 
    /* [string][in] */ const wchar_t *text);

/* client prototype */
/* [fault_status][comm_status] */ error_status_t __stdcall eclair_nvda_cancelSpeech( void);
/* server prototype */
/* [fault_status][comm_status] */ error_status_t __stdcall cancelSpeech( void);

/* client prototype */
/* [fault_status][comm_status] */ error_status_t __stdcall eclair_nvda_brailleMessage( 
    /* [string][in] */ const wchar_t *message);
/* server prototype */
/* [fault_status][comm_status] */ error_status_t __stdcall brailleMessage( 
    /* [string][in] */ const wchar_t *message);


extern handle_t eclair_nvda_binding;


extern RPC_IF_HANDLE eclair_nvda_NvdaController_v1_0_c_ifspec;
extern RPC_IF_HANDLE NvdaController_v1_0_c_ifspec;
extern RPC_IF_HANDLE NvdaController_v1_0_s_ifspec;
#endif /* __NvdaController_INTERFACE_DEFINED__ */

/* Additional Prototypes for ALL interfaces */

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif


