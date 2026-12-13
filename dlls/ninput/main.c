/*
 * Copyright 2018 Andrey Gusev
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

#include <stdarg.h>

#include "windef.h"
#include "winbase.h"
#include "wine/debug.h"

#include "interactioncontext.h"

WINE_DEFAULT_DEBUG_CHANNEL(ninput);

struct interaction_context
{
    BOOL filter_pointers;
};

static struct interaction_context *context_from_handle(HINTERACTIONCONTEXT handle)
{
    return (struct interaction_context *)handle;
}

HRESULT WINAPI CreateInteractionContext(HINTERACTIONCONTEXT *handle)
{
    struct interaction_context *context;

    TRACE("handle %p.\n", handle);

    if (!handle)
        return E_POINTER;

    if (!(context = malloc(sizeof(*context))))
        return E_OUTOFMEMORY;

    context->filter_pointers = TRUE;

    TRACE("Created context %p.\n", context);

    *handle = (HINTERACTIONCONTEXT)context;

    return S_OK;
}

HRESULT WINAPI DestroyInteractionContext(HINTERACTIONCONTEXT handle)
{
    struct interaction_context *context = context_from_handle(handle);

    TRACE("context %p.\n", context);

    if (!context)
        return E_HANDLE;

    free(context);
    return S_OK;
}

HRESULT WINAPI GetPropertyInteractionContext(HINTERACTIONCONTEXT handle,
        INTERACTION_CONTEXT_PROPERTY property, UINT32 *value)
{
    struct interaction_context *context = context_from_handle(handle);

    TRACE("context %p, property %#x, value %p.\n", context, property, value);

    if (!context)
        return E_HANDLE;
    if (!value)
        return E_POINTER;

    switch (property)
    {
        case INTERACTION_CONTEXT_PROPERTY_MEASUREMENT_UNITS:
        case INTERACTION_CONTEXT_PROPERTY_INTERACTION_UI_FEEDBACK:
            FIXME("Unhandled property %#x.\n", property);
            *value = 0;
            return E_NOTIMPL;

        case INTERACTION_CONTEXT_PROPERTY_FILTER_POINTERS:
            *value = context->filter_pointers;
            return S_OK;

        default:
            WARN("Invalid property %#x.\n", property);
            return E_INVALIDARG;
    }
}

HRESULT WINAPI SetPropertyInteractionContext(HINTERACTIONCONTEXT handle,
        INTERACTION_CONTEXT_PROPERTY property, UINT32 value)
{
    struct interaction_context *context = context_from_handle(handle);

    TRACE("context %p, property %#x, value %#x.\n", context, property, value);

    if (!context)
        return E_HANDLE;

    switch (property)
    {
        case INTERACTION_CONTEXT_PROPERTY_MEASUREMENT_UNITS:
        case INTERACTION_CONTEXT_PROPERTY_INTERACTION_UI_FEEDBACK:
            FIXME("Unhandled property %#x.\n", property);
            return E_NOTIMPL;

        case INTERACTION_CONTEXT_PROPERTY_FILTER_POINTERS:
            if (value != FALSE && value != TRUE)
                return E_INVALIDARG;
            context->filter_pointers = value;
            return S_OK;

        default:
            WARN("Invalid property %#x.\n", property);
            return E_INVALIDARG;
    }
}

HRESULT WINAPI SetInteractionConfigurationInteractionContext(HINTERACTIONCONTEXT handle,
        UINT32 count, const INTERACTION_CONTEXT_CONFIGURATION *configuration)
{
    struct interaction_context *context = context_from_handle(handle);

    FIXME("context %p, count %u, configuration %p: stub!.\n", context, count, configuration);

    if (!context)
        return E_HANDLE;
    if (!count)
        return E_INVALIDARG;
    if (!configuration)
        return E_POINTER;

    return S_OK;
}

HRESULT WINAPI RegisterOutputCallbackInteractionContext(HINTERACTIONCONTEXT handle,
        INTERACTION_CONTEXT_OUTPUT_CALLBACK callback, void *data)
{
    struct interaction_context *context = context_from_handle(handle);

    FIXME("context %p, callback %p, data %p: stub!.\n", context, callback, data);

    if (!context)
        return E_HANDLE;

    return S_OK;
}

HRESULT WINAPI ProcessInertiaInteractionContext(HINTERACTIONCONTEXT context)
{
    FIXME("context %p: stub!\n", context);
    return E_NOTIMPL;
}

/* Undocumented function at ordinal 2502 */
HRESULT WINAPI NINPUT_2502(HINTERACTIONCONTEXT *context, void *p1, void *p2)
{
    FIXME("context %p p1 %p p2 %p: stub!\n", context, p1, p2);

    if (!context)
        return E_HANDLE;

    return S_OK;
}

LRESULT WINAPI DefaultInputHandler(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam)
{
    FIXME("(%p, %#x, %Ix, %Ix): stub\n", hwnd, msg, wparam, lparam);
    return 0;
}

HRESULT WINAPI AddPointerInteractionContext(HINTERACTIONCONTEXT handle, UINT32 pointer_id)
{
    FIXME("(%p, %u): stub\n", handle, pointer_id);
    if (!handle) return E_HANDLE;
    return S_OK;
}

HRESULT WINAPI RemovePointerInteractionContext(HINTERACTIONCONTEXT handle, UINT32 pointer_id)
{
    FIXME("(%p, %u): stub\n", handle, pointer_id);
    if (!handle) return E_HANDLE;
    return S_OK;
}

HRESULT WINAPI ResetInteractionContext(HINTERACTIONCONTEXT handle)
{
    FIXME("(%p): stub\n", handle);
    if (!handle) return E_HANDLE;
    return S_OK;
}

HRESULT WINAPI StopInteractionContext(HINTERACTIONCONTEXT handle)
{
    FIXME("(%p): stub\n", handle);
    if (!handle) return E_HANDLE;
    return S_OK;
}

HRESULT WINAPI GetCrossSlideParameterInteractionContext(HINTERACTIONCONTEXT handle,
        DWORD threshold, float *distance)
{
    FIXME("(%p, %lu, %p): stub\n", handle, threshold, distance);
    if (!handle) return E_HANDLE;
    if (!distance) return E_POINTER;
    *distance = 0.0f;
    return S_OK;
}

HRESULT WINAPI SetCrossSlideParametersInteractionContext(HINTERACTIONCONTEXT handle,
        UINT32 count, void *params)
{
    FIXME("(%p, %u, %p): stub\n", handle, count, params);
    if (!handle) return E_HANDLE;
    if (!count || !params) return E_INVALIDARG;
    return S_OK;
}

HRESULT WINAPI GetHoldParameterInteractionContext(HINTERACTIONCONTEXT handle, UINT32 param, float *value)
{
    FIXME("(%p, %u, %p): stub\n", handle, param, value);
    if (!handle) return E_HANDLE;
    if (!value) return E_POINTER;
    *value = 0.0f;
    return S_OK;
}

HRESULT WINAPI SetHoldParameterInteractionContext(HINTERACTIONCONTEXT handle, UINT32 param, float value)
{
    FIXME("(%p, %u, %f): stub\n", handle, param, value);
    if (!handle) return E_HANDLE;
    return S_OK;
}

HRESULT WINAPI GetInertiaParameterInteractionContext(HINTERACTIONCONTEXT handle,
        DWORD param, float *value)
{
    FIXME("(%p, %lu, %p): stub\n", handle, param, value);
    if (!handle) return E_HANDLE;
    if (!value) return E_POINTER;
    *value = 0.0f;
    return S_OK;
}

HRESULT WINAPI SetInertiaParameterInteractionContext(HINTERACTIONCONTEXT handle,
        DWORD param, float value)
{
    FIXME("(%p, %lu, %f): stub\n", handle, param, value);
    if (!handle) return E_HANDLE;
    return S_OK;
}

HRESULT WINAPI GetMouseWheelParameterInteractionContext(HINTERACTIONCONTEXT handle,
        DWORD param, float *value)
{
    FIXME("(%p, %lu, %p): stub\n", handle, param, value);
    if (!handle) return E_HANDLE;
    if (!value) return E_POINTER;
    *value = 0.0f;
    return S_OK;
}

HRESULT WINAPI SetMouseWheelParameterInteractionContext(HINTERACTIONCONTEXT handle,
        DWORD param, float value)
{
    FIXME("(%p, %lu, %f): stub\n", handle, param, value);
    if (!handle) return E_HANDLE;
    return S_OK;
}

HRESULT WINAPI GetTapParameterInteractionContext(HINTERACTIONCONTEXT handle, UINT32 param, float *value)
{
    FIXME("(%p, %u, %p): stub\n", handle, param, value);
    if (!handle) return E_HANDLE;
    if (!value) return E_POINTER;
    *value = 0.0f;
    return S_OK;
}

HRESULT WINAPI SetTapParameterInteractionContext(HINTERACTIONCONTEXT handle, UINT32 param, float value)
{
    FIXME("(%p, %u, %f): stub\n", handle, param, value);
    if (!handle) return E_HANDLE;
    return S_OK;
}

HRESULT WINAPI GetTranslationParameterInteractionContext(HINTERACTIONCONTEXT handle, UINT32 param, float *value)
{
    FIXME("(%p, %u, %p): stub\n", handle, param, value);
    if (!handle) return E_HANDLE;
    if (!value) return E_POINTER;
    *value = 0.0f;
    return S_OK;
}

HRESULT WINAPI SetTranslationParameterInteractionContext(HINTERACTIONCONTEXT handle, UINT32 param, float value)
{
    FIXME("(%p, %u, %f): stub\n", handle, param, value);
    if (!handle) return E_HANDLE;
    return S_OK;
}

HRESULT WINAPI ProcessPointerFramesInteractionContext(HINTERACTIONCONTEXT handle, UINT32 entries_count,
        UINT32 pointer_count, const POINTER_INFO *pointer_info)
{
    FIXME("(%p, %u, %u, %p): stub\n", handle, entries_count, pointer_count, pointer_info);
    if (!handle) return E_HANDLE;
    if (!entries_count || !pointer_count) return E_INVALIDARG;
    if (!pointer_info) return E_POINTER;
    return S_OK;
}

HRESULT WINAPI RegisterOutputCallbackInteractionContext2(HINTERACTIONCONTEXT handle, void *callback, void *data)
{
    FIXME("(%p, %p, %p): stub\n", handle, callback, data);
    if (!handle) return E_HANDLE;
    return S_OK;
}

HRESULT WINAPI SetPivotInteractionContext(HINTERACTIONCONTEXT handle, float x, float y, float radius)
{
    FIXME("(%p, %f, %f, %f): stub\n", handle, x, y, radius);
    if (!handle) return E_HANDLE;
    return S_OK;
}

HRESULT WINAPI BufferPointerPacketsInteractionContext(HINTERACTIONCONTEXT context, UINT32 count, const POINTER_INFO *info)
{
    FIXME("(%p, %u, %p) stub\n", context, count, info);
    if (!context || !info) return E_INVALIDARG;
    return S_OK;
}

HRESULT WINAPI GetInteractionConfigurationInteractionContext(HINTERACTIONCONTEXT context, UINT32 count, INTERACTION_CONTEXT_CONFIGURATION *cfg)
{
    FIXME("(%p, %u, %p) stub\n", context, count, cfg);
    if (!context || !cfg) return E_INVALIDARG;
    return S_OK;
}

HRESULT WINAPI GetStateInteractionContext(HINTERACTIONCONTEXT context, const POINTER_INFO *info, UINT32 *state)
{
    FIXME("(%p, %p, %p) stub\n", context, info, state);
    if (!context || !state) return E_INVALIDARG;
    *state = 0;
    return S_OK;
}

HRESULT WINAPI ProcessBufferedPacketsInteractionContext(HINTERACTIONCONTEXT context)
{
    FIXME("(%p) stub\n", context);
    if (!context) return E_INVALIDARG;
    return S_OK;
}
