/*
 * Win32 advapi functions
 *
 * Copyright 1995 Sven Verdoolaege
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301, USA
 */

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

#include "ntstatus.h"
#define WIN32_NO_STATUS
#include "windef.h"
#include "winbase.h"
#include "winnls.h"
#include "winreg.h"
#include "winternl.h"
#include "winerror.h"
#include "wincred.h"
#include "wct.h"
#include "perflib.h"

#include "wine/debug.h"

#include "advapi32_misc.h"

WINE_DEFAULT_DEBUG_CHANNEL(advapi);

/******************************************************************************
 * GetUserNameA [ADVAPI32.@]
 */
BOOL WINAPI GetUserNameA( LPSTR name, LPDWORD size )
{
    static const char steamuserA[] = {'s','t','e','a','m','u','s','e','r',0};
    if(*size < ARRAY_SIZE(steamuserA)){
        SetLastError( ERROR_INSUFFICIENT_BUFFER );
        *size = ARRAY_SIZE(steamuserA);
        return FALSE;
    }
    memcpy(name, steamuserA, sizeof(steamuserA));
    *size = ARRAY_SIZE(steamuserA);
    return TRUE;
}

/******************************************************************************
 * GetUserNameW [ADVAPI32.@]
 */
BOOL WINAPI GetUserNameW( LPWSTR name, LPDWORD size )
{
    static const WCHAR steamuserW[] = {'s','t','e','a','m','u','s','e','r',0};
    if(*size < ARRAY_SIZE(steamuserW)){
        SetLastError( ERROR_INSUFFICIENT_BUFFER );
        *size = ARRAY_SIZE(steamuserW);
        return FALSE;
    }
    memcpy(name, steamuserW, sizeof(steamuserW));
    *size = ARRAY_SIZE(steamuserW);
    return TRUE;
}

/******************************************************************************
 * GetCurrentHwProfileA [ADVAPI32.@]
 *
 * Get the current hardware profile.
 *
 * PARAMS
 *  pInfo [O] Destination for hardware profile information.
 *
 * RETURNS
 *  Success: TRUE. pInfo is updated with the hardware profile details.
 *  Failure: FALSE.
 */
BOOL WINAPI GetCurrentHwProfileA(LPHW_PROFILE_INFOA pInfo)
{
	FIXME("(%p) semi-stub\n", pInfo);
	pInfo->dwDockInfo = DOCKINFO_DOCKED;
	strcpy(pInfo->szHwProfileGuid,"{12340001-1234-1234-1234-123456789012}");
	strcpy(pInfo->szHwProfileName,"Wine Profile");
	return TRUE;
}

/******************************************************************************
 * GetCurrentHwProfileW [ADVAPI32.@]
 *
 * See GetCurrentHwProfileA.
 */
BOOL WINAPI GetCurrentHwProfileW(LPHW_PROFILE_INFOW pInfo)
{
       FIXME("(%p)\n", pInfo);
       return FALSE;
}


/**************************************************************************
 *	IsTextUnicode (ADVAPI32.@)
 *
 * Attempt to guess whether a text buffer is Unicode.
 *
 * PARAMS
 *  buf   [I] Text buffer to test
 *  len   [I] Length of buf
 *  flags [O] Destination for test results
 *
 * RETURNS
 *  TRUE if the buffer is likely Unicode, FALSE otherwise.
 */
BOOL WINAPI IsTextUnicode( LPCVOID buf, INT len, LPINT flags )
{
    return RtlIsTextUnicode( buf, len, flags );
}


/******************************************************************************
 * AbortSystemShutdownA [ADVAPI32.@]
 *
 * Stop a system shutdown if one is in progress.
 *
 * PARAMS
 *  lpMachineName [I] Name of machine to not shutdown.
 *
 * RETURNS
 *  Success: TRUE.
 *  Failure: FALSE.
 *
 * NOTES
 *  The Wine implementation of this function is a harmless stub.
 */
BOOL WINAPI AbortSystemShutdownA( LPSTR lpMachineName )
{
    TRACE("stub %s (harmless)\n", debugstr_a(lpMachineName));
    return TRUE;
}

/******************************************************************************
 * AbortSystemShutdownW [ADVAPI32.@]
 *
 * See AbortSystemShutdownA.
 */
BOOL WINAPI AbortSystemShutdownW( LPWSTR lpMachineName )
{
    TRACE("stub %s (harmless)\n", debugstr_w(lpMachineName));
    return TRUE;
}

/******************************************************************************
 * InitiateSystemShutdownExA [ADVAPI32.@]
 *
 * Initiate a shutdown or optionally restart the computer.
 *
 * PARAMS
 *  lpMachineName    [I] Network name of machine to shutdown.
 *  lpMessage        [I] Message displayed in shutdown dialog box.
 *  dwTimeout        [I] Number of seconds dialog is displayed before shutdown.
 *  bForceAppsClosed [I] If TRUE, apps close without saving, else dialog is
 *                       displayed requesting user to close apps.
 *  bRebootAfterShutdown [I] If TRUE, system reboots after restart, else the
 *                           system flushes all caches to disk and clears
 *                           the screen
 *  dwReason [I] Reason for shutting down.  Must be a system shutdown reason
 *               code.
 *
 *  RETURNS
 *   Success: TRUE
 *   Failure: FALSE
 *
 *  NOTES
 *   if lpMachineName is NULL, the local computer is shutdown.
 */
BOOL WINAPI InitiateSystemShutdownExA( LPSTR lpMachineName, LPSTR lpMessage,
         DWORD dwTimeout, BOOL bForceAppsClosed, BOOL bRebootAfterShutdown,
         DWORD dwReason)
{
     FIXME("%s %s %ld %d %d %#lx\n", debugstr_a(lpMachineName),
            debugstr_a(lpMessage), dwTimeout, bForceAppsClosed,
            bRebootAfterShutdown, dwReason);
     return TRUE;
} 

/******************************************************************************
 * InitiateSystemShutdownExW [ADVAPI32.@]
 *
 * See InitiateSystemShutdownExA.
 */
BOOL WINAPI InitiateSystemShutdownExW( LPWSTR lpMachineName, LPWSTR lpMessage,
         DWORD dwTimeout, BOOL bForceAppsClosed, BOOL bRebootAfterShutdown,
         DWORD dwReason)
{
     FIXME("%s %s %ld %d %d %#lx\n", debugstr_w(lpMachineName),
            debugstr_w(lpMessage), dwTimeout, bForceAppsClosed,
            bRebootAfterShutdown, dwReason);
     return TRUE;
} 

BOOL WINAPI InitiateSystemShutdownA( LPSTR lpMachineName, LPSTR lpMessage, DWORD dwTimeout,
                                     BOOL bForceAppsClosed, BOOL bRebootAfterShutdown )
{
    return InitiateSystemShutdownExA( lpMachineName, lpMessage, dwTimeout,
                                      bForceAppsClosed, bRebootAfterShutdown,
                                      SHTDN_REASON_MAJOR_LEGACY_API );
}

BOOL WINAPI InitiateSystemShutdownW( LPWSTR lpMachineName, LPWSTR lpMessage, DWORD dwTimeout,
                                     BOOL bForceAppsClosed, BOOL bRebootAfterShutdown )
{
    return InitiateSystemShutdownExW( lpMachineName, lpMessage, dwTimeout,
                                      bForceAppsClosed, bRebootAfterShutdown,
                                      SHTDN_REASON_MAJOR_LEGACY_API );
}

/***********************************************************************
 *     InitiateShutdownA [ADVAPI32.@]
 */
DWORD WINAPI InitiateShutdownA(char *name, char *message, DWORD seconds, DWORD flags, DWORD reason)
{
    FIXME("%s, %s, %ld, %ld, %ld stub\n", debugstr_a(name), debugstr_a(message), seconds, flags, reason);
    return ERROR_CALL_NOT_IMPLEMENTED;
}

/***********************************************************************
 *     InitiateShutdownW [ADVAPI32.@]
 */
DWORD WINAPI InitiateShutdownW(WCHAR *name, WCHAR *message, DWORD seconds, DWORD flags, DWORD reason)
{
    FIXME("%s, %s, %ld, %ld, %ld stub\n", debugstr_w(name), debugstr_w(message), seconds, flags, reason);
    return ERROR_CALL_NOT_IMPLEMENTED;
}

BOOL WINAPI LogonUserA( LPCSTR lpszUsername, LPCSTR lpszDomain, LPCSTR lpszPassword,
                        DWORD dwLogonType, DWORD dwLogonProvider, PHANDLE phToken )
{
    WCHAR *usernameW = NULL, *domainW = NULL, *passwordW = NULL;
    BOOL ret = FALSE;

    TRACE("%s %s %p 0x%08lx 0x%08lx %p\n", debugstr_a(lpszUsername),
          debugstr_a(lpszDomain), lpszPassword, dwLogonType, dwLogonProvider, phToken);

    if (lpszUsername && !(usernameW = strdupAW( lpszUsername ))) return FALSE;
    if (lpszDomain && !(domainW = strdupAW( lpszUsername ))) goto done;
    if (lpszPassword && !(passwordW = strdupAW( lpszPassword ))) goto done;

    ret = LogonUserW( usernameW, domainW, passwordW, dwLogonType, dwLogonProvider, phToken );

done:
    free( usernameW );
    free( domainW );
    free( passwordW );
    return ret;
}

BOOL WINAPI LogonUserW( LPCWSTR lpszUsername, LPCWSTR lpszDomain, LPCWSTR lpszPassword,
                        DWORD dwLogonType, DWORD dwLogonProvider, PHANDLE phToken )
{
    FIXME("%s %s %p 0x%08lx 0x%08lx %p - stub\n", debugstr_w(lpszUsername),
          debugstr_w(lpszDomain), lpszPassword, dwLogonType, dwLogonProvider, phToken);

    *phToken = (HANDLE *)0xdeadbeef;
    return TRUE;
}

typedef UINT (WINAPI *fnMsiProvideComponentFromDescriptor)(LPCWSTR,LPWSTR,DWORD*,DWORD*);

DWORD WINAPI CommandLineFromMsiDescriptor( WCHAR *szDescriptor,
                    WCHAR *szCommandLine, DWORD *pcchCommandLine )
{
    fnMsiProvideComponentFromDescriptor mpcfd;
    HMODULE hmsi;
    UINT r = ERROR_CALL_NOT_IMPLEMENTED;

    TRACE("%s %p %p\n", debugstr_w(szDescriptor), szCommandLine, pcchCommandLine);

    hmsi = LoadLibraryW( L"msi" );
    if (!hmsi)
        return r;
    mpcfd = (fnMsiProvideComponentFromDescriptor)GetProcAddress( hmsi,
                                                                 "MsiProvideComponentFromDescriptorW" );
    if (mpcfd)
        r = mpcfd( szDescriptor, szCommandLine, pcchCommandLine, NULL );
    FreeLibrary( hmsi );
    return r;
}

/***********************************************************************
 *      RegisterWaitChainCOMCallback (ole32.@)
 */
void WINAPI RegisterWaitChainCOMCallback(PCOGETCALLSTATE call_state_cb,
                                         PCOGETACTIVATIONSTATE activation_state_cb)
{
    FIXME("%p, %p\n", call_state_cb, activation_state_cb);
}

HWCT WINAPI OpenThreadWaitChainSession(DWORD flags, PWAITCHAINCALLBACK callback)
{
    FIXME("flags %ld, callback %p stub!\n", flags, callback);
    SetLastError(ERROR_NOT_SUPPORTED);
    return NULL;
}

BOOL WINAPI GetThreadWaitChain(HWCT handle, DWORD_PTR ctx, DWORD flags, DWORD thread_id, DWORD *node_count,
    WAITCHAIN_NODE_INFO *node_info_arr, BOOL *is_cycle)
{
    FIXME( "handle %p, ctx %Ix, flags %ld, thread_id %ld, node_count %p, node_info_arr %p, is_cycle %p stub!\n",
           handle, ctx, flags, thread_id, node_count, node_info_arr, is_cycle );
    SetLastError(ERROR_NOT_SUPPORTED);
    return FALSE;
}

ULONG WINAPI PerfCloseQueryHandle( HANDLE query )
{
    FIXME( "query %p stub.\n", query );

    return ERROR_SUCCESS;
}

ULONG WINAPI PerfOpenQueryHandle( const WCHAR *machine, HANDLE *query )
{
    FIXME( "machine %s, query %p.\n", debugstr_w(machine), query );

    if (!query) return ERROR_INVALID_PARAMETER;
    *query = (HANDLE)0xdeadbeef;

    return ERROR_SUCCESS;
}

ULONG WINAPI PerfAddCounters( HANDLE query, PERF_COUNTER_IDENTIFIER *id, DWORD size )
{
    FIXME( "query %p, id %p, size %lu stub.\n", query, id, size );

    if (!id || size < sizeof(*id) || id->Size < sizeof(*id)) return ERROR_INVALID_PARAMETER;

    id->Status = ERROR_WMI_GUID_NOT_FOUND;
    return ERROR_SUCCESS;
}

ULONG WINAPI PerfQueryCounterData( HANDLE query, PERF_DATA_HEADER *data, DWORD data_size, DWORD *size_needed )
{
    FIXME( "query %p, data %p, data_size %lu, size_needed %p stub.\n", query, data, data_size, size_needed );

    if (!size_needed) return ERROR_INVALID_PARAMETER;

    *size_needed = sizeof(PERF_DATA_HEADER);

    if (!data || data_size < sizeof(PERF_DATA_HEADER)) return ERROR_NOT_ENOUGH_MEMORY;

    data->dwTotalSize = sizeof(PERF_DATA_HEADER);
    data->dwNumCounters = 0;
    QueryPerformanceCounter( (LARGE_INTEGER *)&data->PerfTimeStamp );
    QueryPerformanceFrequency( (LARGE_INTEGER *)&data->PerfFreq );
    GetSystemTimeAsFileTime( (FILETIME *)&data->PerfTime100NSec );
    FileTimeToSystemTime( (FILETIME *)&data->PerfTime100NSec, &data->SystemTime );

    return ERROR_SUCCESS;
}

ULONG WINAPI PerfIncrementULongCounterValue( HANDLE provider, PPERF_COUNTERSET_INSTANCE instance,
                                             ULONG counter_id, ULONG value )
{
    TRACE( "(%p, %p, %lu, %lu)\n", provider, instance, counter_id, value );
    return ERROR_SUCCESS;
}

ULONG WINAPI PerfDecrementULongCounterValue( HANDLE provider, PPERF_COUNTERSET_INSTANCE instance,
                                             ULONG counter_id, ULONG value )
{
    TRACE( "(%p, %p, %lu, %lu)\n", provider, instance, counter_id, value );
    return ERROR_SUCCESS;
}

ULONG WINAPI PerfIncrementULongLongCounterValue( HANDLE provider, PPERF_COUNTERSET_INSTANCE instance,
                                                 ULONG counter_id, ULONGLONG value )
{
    TRACE( "(%p, %p, %lu, %s)\n", provider, instance, counter_id, wine_dbgstr_longlong(value) );
    return ERROR_SUCCESS;
}

ULONG WINAPI PerfDecrementULongLongCounterValue( HANDLE provider, PPERF_COUNTERSET_INSTANCE instance,
                                                 ULONG counter_id, ULONGLONG value )
{
    TRACE( "(%p, %p, %lu, %s)\n", provider, instance, counter_id, wine_dbgstr_longlong(value) );
    return ERROR_SUCCESS;
}

PPERF_COUNTERSET_INSTANCE WINAPI PerfQueryInstance( HANDLE provider, LPCGUID guid, LPCWSTR name, ULONG id )
{
    FIXME( "(%p, %s, %s, %lu): stub\n", provider, debugstr_guid(guid), debugstr_w(name), id );
    SetLastError( ERROR_NOT_FOUND );
    return NULL;
}

ULONG WINAPI PerfDeleteCounters( HANDLE query, void *specs, DWORD size )
{
    FIXME( "(%p, %p, %lu): stub\n", query, specs, size );
    return ERROR_SUCCESS;
}

ULONG WINAPI PerfEnumerateCounterSet( LPCWSTR machine, LPGUID guids, DWORD count, LPDWORD actual )
{
    FIXME( "(%s, %p, %lu, %p): stub\n", debugstr_w(machine), guids, count, actual );
    if (actual) *actual = 0;
    return ERROR_SUCCESS;
}

ULONG WINAPI PerfEnumerateCounterSetInstances( LPCWSTR machine, LPCGUID guid, void *header, DWORD size, LPDWORD actual )
{
    FIXME( "(%s, %s, %p, %lu, %p): stub\n", debugstr_w(machine), debugstr_guid(guid), header, size, actual );
    if (actual) *actual = 0;
    return ERROR_SUCCESS;
}

ULONG WINAPI PerfQueryCounterInfo( HANDLE query, void *info, DWORD size, LPDWORD actual )
{
    FIXME( "(%p, %p, %lu, %p): stub\n", query, info, size, actual );
    if (actual) *actual = 0;
    return ERROR_SUCCESS;
}

ULONG WINAPI PerfQueryCounterSetRegistrationInfo( LPCWSTR machine, LPCGUID guid, ULONG info_code,
                                                  DWORD req_id, LPBYTE buf, DWORD size, LPDWORD actual )
{
    FIXME( "(%s, %s, %lu): stub\n", debugstr_w(machine), debugstr_guid(guid), info_code );
    if (actual) *actual = 0;
    return ERROR_NOT_FOUND;
}

BOOL WINAPI OperationStart( void *params )
{
    TRACE( "(%p)\n", params );
    return TRUE;
}

BOOL WINAPI OperationEnd( void *params )
{
    TRACE( "(%p)\n", params );
    return TRUE;
}

void WINAPI CloseThreadWaitChainSession( HANDLE handle )
{
    TRACE( "(%p)\n", handle );
}

BOOL WINAPI CheckForHiberboot( BOOLEAN *hiberboot, BOOLEAN clear )
{
    if (hiberboot) *hiberboot = FALSE;
    return TRUE;
}

DWORD WINAPI ProcessIdleTasks( void )
{
    return ERROR_SUCCESS;
}

DWORD WINAPI ProcessIdleTasksW( HWND a1, HINSTANCE a2, LPWSTR a3, int a4 )
{
    return ERROR_SUCCESS;
}

DWORD WINAPI RegisterIdleTask( DWORD id, HANDLE *handle, HANDLE *start_evt, HANDLE *stop_evt )
{
    if (handle) *handle = NULL;
    return ERROR_NOT_SUPPORTED;
}

void WINAPI UnregisterIdleTask( HANDLE handle, HANDLE start_evt, HANDLE stop_evt )
{
}

DWORD WINAPI InstallApplication( void *install_info )
{
    FIXME( "(%p): stub\n", install_info );
    return ERROR_CALL_NOT_IMPLEMENTED;
}

DWORD WINAPI UninstallApplication( WCHAR *product_code, DWORD status )
{
    FIXME( "(%s, %lu): stub\n", debugstr_w(product_code), status );
    return ERROR_CALL_NOT_IMPLEMENTED;
}

DWORD WINAPI GetManagedApplications( GUID *category, DWORD query_flags, DWORD info_level, DWORD *count, void **apps )
{
    if (count) *count = 0;
    if (apps) *apps = NULL;
    return ERROR_SUCCESS;
}

DWORD WINAPI GetLocalManagedApplications( BOOL all_users, DWORD *count, void **apps )
{
    if (count) *count = 0;
    if (apps) *apps = NULL;
    return ERROR_SUCCESS;
}

void WINAPI GetLocalManagedApplicationData( WCHAR *product_code, LPWSTR *display_name, LPWSTR *support_url )
{
    if (display_name) *display_name = NULL;
    if (support_url) *support_url = NULL;
}

DWORD WINAPI GetManagedApplicationCategories( DWORD reserved, void *categories )
{
    return ERROR_SUCCESS;
}

DWORD WINAPI NpGetUserName( HANDLE pipe, LPWSTR user_name, DWORD len )
{
    return ERROR_CALL_NOT_IMPLEMENTED;
}

DWORD WINAPI MSChapSrvChangePassword( LPWSTR server, LPWSTR user, BOOLEAN lm_present, void *lm_old,
                                      void *lm_new, void *nt_old, void *nt_new )
{
    return ERROR_NOT_SUPPORTED;
}

DWORD WINAPI MSChapSrvChangePassword2( LPWSTR server, LPWSTR user, void *nt_new, void *nt_old,
                                       BOOLEAN lm_present, void *lm_new, void *lm_old )
{
    return ERROR_NOT_SUPPORTED;
}

BOOL WINAPI LogonSecondaryUserIntoSessionW( LPCWSTR user, LPCWSTR domain, LPCWSTR pwd, DWORD flags, HANDLE *token )
{
    if (token) *token = NULL;
    SetLastError( ERROR_NOT_SUPPORTED );
    return FALSE;
}

BOOL WINAPI LogoffSecondaryUserFromSessionW( HANDLE token )
{
    SetLastError( ERROR_NOT_SUPPORTED );
    return FALSE;
}

NTSTATUS WINAPI SystemFunction028( void *ctx, void *key )
{
    return STATUS_NOT_IMPLEMENTED;
}

NTSTATUS WINAPI SystemFunction029( void *ctx, void *key )
{
    return STATUS_NOT_IMPLEMENTED;
}

NTSTATUS WINAPI SystemFunction033( void *ctx, void *key )
{
    return STATUS_NOT_IMPLEMENTED;
}

NTSTATUS WINAPI SystemFunction034( void *ctx, void *key )
{
    return STATUS_NOT_IMPLEMENTED;
}
