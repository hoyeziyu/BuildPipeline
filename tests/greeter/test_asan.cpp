#include <gtest/gtest.h>

// Lesson sample: returning the address of a local is undefined behavior.
// With ASAN_OPTIONS=detect_stack_use_after_return=1 the process should abort
// on the read below. noinline/optnone stop the compiler from turning this
// into a constant nullptr, which hides the bug from ASan.
#if defined(__GNUC__)
#pragma GCC diagnostic ignored "-Wreturn-local-addr"
#endif

#if defined(__clang__)
__attribute__((noinline, optnone))
#elif defined(__GNUC__)
__attribute__((noinline, optimize("O0")))
#endif
const char*
getDanglingPointer() {
    char local_buffer[] = "This is temporary";
    return local_buffer;
}

TEST(ASanRuntimeOptionTests, FailsToDetectUseAfterReturnByDefault) {
    const char* dangling_ptr = getDanglingPointer();
    char first_char = dangling_ptr[0];
    EXPECT_NE(first_char, '\0');
}
