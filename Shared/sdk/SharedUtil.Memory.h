/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        SharedUtil.Memory.h
 *
 *  Multi Theft Auto is available from https://multitheftauto.com/
 *
 *****************************************************************************/

#pragma once

#include <stddef.h>

#define CUSTOM_EXCEPTION_CODE_OOM 0xE03B10C0  // -533000000

namespace SharedUtil
{
    struct ProcessMemoryStats
    {
        size_t virtualMemorySize;
        size_t residentMemorySize;
        size_t sharedMemorySize;
        size_t privateMemorySize;
    };

    bool TryGetProcessMemoryStats(ProcessMemoryStats& out);

    void SetMemoryAllocationFailureHandler();

    //
    // While an instance is alive, a failed operator new on the same thread in the same module is reported to
    // the caller (std::bad_alloc, or nullptr from new (std::nothrow)) instead of terminating the process through
    // the handler installed by SetMemoryAllocationFailureHandler. Only for code that catches and fails gracefully.
    //
    class CAllocationFailureTolerance
    {
    public:
        CAllocationFailureTolerance() noexcept;
        ~CAllocationFailureTolerance() noexcept;

        CAllocationFailureTolerance(const CAllocationFailureTolerance&) = delete;
        CAllocationFailureTolerance& operator=(const CAllocationFailureTolerance&) = delete;
    };
}  // namespace SharedUtil
