/*****************************************************************************
 *
 *  PROJECT:     Multi Theft Auto
 *  LICENSE:     See LICENSE in the top level directory
 *  FILE:        Tests/client/SharedUtilMemory_Tests.cpp
 *  PURPOSE:     Tests for the allocation failure handler in SharedUtil.Memory
 *
 *  Multi Theft Auto is available from https://www.multitheftauto.com/
 *
 *****************************************************************************/

#include <gtest/gtest.h>
#include <SharedUtil.h>
#include <SharedUtil.Memory.h>
#include <limits>
#include <new>

using namespace SharedUtil;

namespace
{
    // No process can satisfy this, on 32-bit or 64-bit. Volatile so the compiler cannot fold the allocation away.
    volatile size_t g_impossibleAllocationSize = std::numeric_limits<size_t>::max() / 2;

    // Installs the handler the client modules run with, and removes it again so a failed
    // allocation in another test is not turned into CUSTOM_EXCEPTION_CODE_OOM.
    class AllocationFailureTolerance : public ::testing::Test
    {
    protected:
        void SetUp() override { SetMemoryAllocationFailureHandler(); }
        void TearDown() override { std::set_new_handler(nullptr); }
    };
}  // namespace

// new (std::nothrow) calls the new handler before it returns nullptr, so without the
// tolerance scope the handler ends the process and the nullptr is never seen
TEST_F(AllocationFailureTolerance, NothrowNewReturnsNull)
{
    CAllocationFailureTolerance tolerance;

    char* memory = new (std::nothrow) char[g_impossibleAllocationSize];
    EXPECT_EQ(memory, nullptr);
    delete[] memory;
}

// The same goes for std::bad_alloc: this is what lets FileLoad(std::nothrow, ...) reach its catch block
TEST_F(AllocationFailureTolerance, ThrowingNewThrowsBadAlloc)
{
    CAllocationFailureTolerance tolerance;

    bool caught = false;

    try
    {
        char* memory = new char[g_impossibleAllocationSize];
        delete[] memory;
    }
    catch (const std::bad_alloc&)
    {
        caught = true;
    }

    EXPECT_TRUE(caught);
}

// Scopes nest: leaving an inner scope must not end the outer one
TEST_F(AllocationFailureTolerance, NestedScopes)
{
    CAllocationFailureTolerance outer;

    {
        CAllocationFailureTolerance inner;
    }

    char* memory = new (std::nothrow) char[g_impossibleAllocationSize];
    EXPECT_EQ(memory, nullptr);
    delete[] memory;
}

#if defined(_WIN32) && GTEST_HAS_DEATH_TEST
// Outside a tolerance scope nothing changes: a failed allocation still ends the process.
// (Google Test catches the CUSTOM_EXCEPTION_CODE_OOM exception in the child, so only the death is checked.)
TEST_F(AllocationFailureTolerance, FatalOutsideScope)
{
    {
        CAllocationFailureTolerance tolerance;
    }

    EXPECT_DEATH(
        {
            char* memory = new (std::nothrow) char[g_impossibleAllocationSize];
            delete[] memory;
        },
        "");
}
#endif
