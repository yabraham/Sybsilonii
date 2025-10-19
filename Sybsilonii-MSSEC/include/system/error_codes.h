
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    status_codes.h                                                                  **
 **  Description: Header file for the definition of system status and error codes.                **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham <yaniv.abraham@yahoo.com>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 *  1. Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 *  2. Redistributions in binary form must reproduce the above copyright
 *     notice, this list of conditions and the following disclaimer in the
 *     documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY YANIV ABRAHAM AND CONTRIBUTORS “AS IS” AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL YANIV ABRAHAM OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_ERROR_CODES_H__ )
#define __SYBSILONII_ERROR_CODES_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <system/configuration.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

typedef enum {

	Status_Code_OK,											/* Self explanatory */
	Status_Code_ERROR_Function_Specific_0,				/* Function-specific error code 1 */
	Status_Code_ERROR_Function_Specific_1,				/* Function-specific error code 1 */
	Status_Code_ERROR_Function_Specific_2,				/* Function-specific error code 2 */
	Status_Code_ERROR_Function_Specific_3,				/* Function-specific error code 3 */
	Status_Code_ERROR_Function_Specific_4,				/* Function-specific error code 4 */
	Status_Code_ERROR_Function_Specific_5,				/* Function-specific error code 5 */
	Status_Code_ERROR_Function_Specific_6,				/* Function-specific error code 6 */
	Status_Code_ERROR_Function_Specific_7,				/* Function-specific error code 7 */
	Status_Code_ERROR_Function_Specific_8,				/* Function-specific error code 8 */
/*	Status_Code_ERROR_Function_Specific_n,		*/		/* Function-specific error code n */
	Status_Code_ERROR_General_Fault			= 100,	/* EFAULT */
	Status_Code_ERROR_Out_Of_Memory,						/* ENOMEM (Cannot allocate memory) */
	Status_Code_ERROR_Overflow,							/* Overflow */
	Status_Code_ERROR_Permission_Denied,				/* Operation not permitted due to inproper permissions */
	Status_Code_ERROR_Entry_Not_Found,					/* No such entry such as file or directory */
	Status_Code_ERROR_No_Such_Thread,					/* No such thread */
	Status_Code_ERROR_Resource_Contention,				/* Contention observed on access to a resource */
	Status_Code_ERROR_System_Call,						/* Generic system call error */
	Status_Code_ERROR_Invalid_Syscall_Function,		/* Invalid or unrecognized system call */
	Status_Code_ERROR_Invalid_Syscall_Parameters,	/* Invalid parameters were passed to the system call */
	Status_Code_ERROR_Interrupted_Syscall,				/* EINTR (Interrupted system call) */
	Status_Code_ERROR_EIO,									/* Input/output error */
	Status_Code_ERROR_Device_Not_Configured,			/* Device not configured */
	Status_Code_ERROR_E2BIG,								/* Argument list too long */
	Status_Code_ERROR_Exec_Format_Error,				/* ENOEXEC (Exec format error) */
	Status_Code_ERROR_Bad_File_Descriptor,				/* EBADF (Bad file descriptor) */
	Status_Code_ERROR_Deadlock,							/* EDEADLK (Resource deadlock avoided) */
	Status_Code_ERROR_Timeout,								/* General timeout error */
	Status_Code_ERROR_Address_Mapping,					/* Cannot map virtual address */
	Status_Code_ERROR_Access_Denied,						/* EACCESS (Access Denied) */
	Status_Code_ERROR_Device_Busy,						/* (EBUSY) Device busy */
	Status_Code_ERROR_Object_Exist,						/* Object already exists (overwrite is forbidden) */
	Status_Code_ERROR_File_Exist,							/* (EEXIST) File exists */
	Status_Code_ERROR_Feature_Not_Supported,			/* Feature not supported by the architecture */
	Status_Code_ERROR_Op_Not_Supported,					/* Operation not supported by device */
	Status_Code_ERROR_Invalid_Argument,					/* EINVAR (Invalid argument) */
	Status_Code_ERROR_Invalid_Object,					/* EINOBJ (Invalid object) */
	Status_Code_ERROR_System_Too_Many_Opened_Files,	/* Too many open files in system */
	Status_Code_ERROR_Too_Many_Opened_Files,			/* Too many open files */
	Status_Code_ERROR_Invalid_IO_Command,				/* Inappropriate I/O command for device */
	Status_Code_ERROR_File_Too_Big,						/* File too large */
	Status_Code_ERROR_No_Storage_Space,					/* No space left on device */
	Status_Code_ERROR_Unaligned_Address,				/* Address is not naturally aligned */

	Status_Code_ERROR_Illegal_Seek,						/* Illegal seek */
	Status_Code_ERROR_Read_Only_Filesystem,			/* Read-only file system */
	Status_Code_ERROR_EMLINK,								/* Too many links */

	Status_Code_ERROR_Out_Of_Range,						/* Out of range */
	Status_Code_ERROR_Out_Of_Bounds,						/* Out of bounds */

/* math software */
	Status_Code_ERROR_EDOM,									/* Numerical argument out of domain */
	Status_Code_ERROR_ERANGE,								/* Result too large or too small */

/* non-blocking and interrupt I/O */
	Status_Code_ERROR_EAGAIN,								/* Resource temporarily unavailable */
	Status_Code_ERROR_EINPROGRESS,						/* Operation now in progress */
	Status_Code_ERROR_EALREADY,							/* Operation already in progress */

/* ipc/network software -- argument errors */
	Status_Code_ERROR_Message_Too_Big,					/* Message too long */
	Status_Code_ERROR_Socket_Domain_Not_Supported,	/* Socket type not supported */
	Status_Code_ERROR_Operation_Not_Supported,		/* Operation not supported */
	Status_Code_ERROR_Protocol_Not_Supported,			/* Protocol family not supported */
	Status_Code_ERROR_EAFNOSUPPORT,						/* Address family not supported by protocol family */
	Status_Code_ERROR_Address_In_Use,					/* Address already in use */

/* ipc/network software -- operational errors */
	Status_Code_ERROR_Network_Iface_Down,				/* Network is down */
	Status_Code_ERROR_Network_Unreachable,				/* Network is unreachable */
	Status_Code_ERROR_ENETRESET,							/* Network dropped connection on reset */
	Status_Code_ERROR_ECONNABORTED,						/* Software caused connection abort */
	Status_Code_ERROR_ECONNRESET,							/* Connection reset by peer */
	Status_Code_ERROR_ENOBUFS,								/* No buffer space available */
	Status_Code_ERROR_EISCONN,								/* Socket is already connected */
	Status_Code_ERROR_ENOTCONN,							/* Socket is not connected */
	Status_Code_ERROR_ESHUTDOWN,							/* Can't send after socket shutdown */
	Status_Code_ERROR_ETOOMANYREFS,						/* Too many references: cannot splice */
	Status_Code_ERROR_ETIMEDOUT,							/* Operation timed out */
	Status_Code_ERROR_Connection_Refused,				/* Connection refused */

	Status_Code_ERROR_Filename_Too_Long,				/* File name too long */

/* should be rearranged */
	Status_Code_ERROR_Host_Is_Down,						/* Host is down */
	Status_Code_ERROR_Host_Unreachable,					/* No route to host */
	Status_Code_ERROR_ENOTEMPTY,							/* Directory not empty */

/* quotas & mush */
	Status_Code_ERROR_EPROCLIM,							/* Too many processes */
	Status_Code_ERROR_EUSERS,								/* Too many users */
	Status_Code_ERROR_EDQUOT,								/* Disc quota exceeded */

/* Network File System */
	Status_Code_ERROR_ESTALE,								/* Stale NFS file handle */
	Status_Code_ERROR_EREMOTE,								/* Too many levels of remote in path */
	Status_Code_ERROR_EBADRPC,								/* RPC struct is bad */
	Status_Code_ERROR_ERPCMISMATCH,						/* RPC version wrong */
	Status_Code_ERROR_EPROGUNAVAIL,						/* RPC prog. not avail */
	Status_Code_ERROR_EPROGMISMATCH,						/* Program version wrong */
	Status_Code_ERROR_EPROCUNAVAIL,						/* Bad procedure for program */

	Status_Code_ERROR_ENOLCK,								/* No locks available */
	Status_Code_ERROR_ENOSYS,								/* Function not implemented */

	Status_Code_ERROR_EFTYPE,								/* Inappropriate file type or format */
	Status_Code_ERROR_EAUTH,								/* Authentication error */
	Status_Code_ERROR_ENEEDAUTH,							/* Need authenticator */

/* SystemV IPC */
	Status_Code_ERROR_EIDRM,								/* Identifier removed */
	Status_Code_ERROR_ENOMSG,								/* No message of desired type */
	Status_Code_ERROR_EOVERFLOW,							/* Value too large to be stored in data type */

/* Wide/multibyte-character handling, ISO/IEC 9899/AMD1:1995 */
	Status_Code_ERROR_EILSEQ,								/* Illegal byte sequence */

/* From IEEE Std 1003.1-2001 */
/* Base, Realtime, Threads or Thread Priority Scheduling option errors */
	Status_Code_ERROR_ENOTSUP,								/* Not supported */

/* Realtime option errors */
	Status_Code_ERROR_ECANCELED,							/* Operation canceled */

/* Realtime, XSI STREAMS option errors */
	Status_Code_ERROR_EBADMSG,								/* Bad or Corrupt message */

/* XSI STREAMS option errors  */
	Status_Code_ERROR_ENODATA,								/* No message available */
	Status_Code_ERROR_ENOSR,								/* No STREAM resources */
	Status_Code_ERROR_ENOSTR,								/* Not a STREAM */
	Status_Code_ERROR_ETIME,								/* STREAM ioctl timeout */

/* File system extended attribute errors */
	Status_Code_ERROR_ENOATTR,								/* Attribute not found */

/* Realtime, XSI STREAMS option errors */
	Status_Code_ERROR_EMULTIHOP,							/* Multihop attempted */
	Status_Code_ERROR_ENOLINK,								/* Link has been severed */
	Status_Code_ERROR_Protocol_Error,					/* EPROTO (Protocol error) */

	Status_Code_ERROR_LAST,									/* Must equal largest error index */

} status_code_t;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_ERROR_CODES_H__ */
