#include <stdio.h>

int main(void) {
    puts("Hello, Bazel!");

#if defined(__clang__)
    printf("Compiler: Clang %s\n", __clang_version__);
#elif defined(__GNUC__)
    printf("Compiler: GCC %s\n", __VERSION__);
#elif defined(_MSC_VER)
    printf("Compiler: MSVC %d\n", _MSC_VER);
#else
    puts("Compiler: unknown");
#endif

    return 0;
}
