load("@bazel_tools//tools/build_defs/cc:action_names.bzl", "ACTION_NAMES")
load(
    "@bazel_tools//tools/cpp:cc_toolchain_config_lib.bzl",
    "artifact_name_pattern",
    "feature",
    "flag_group",
    "flag_set",
    "tool_path",
)
load("@rules_cc//cc/common:cc_common.bzl", "cc_common")

def _impl(ctx):
    if ctx.attr.linux_local:
        return cc_common.create_cc_toolchain_config_info(
            ctx = ctx,
            toolchain_identifier = "linux_x86_64_local",
            host_system_name = "local",
            target_system_name = "x86_64-linux-gnu",
            target_cpu = "x86_64",
            target_libc = "glibc",
            compiler = "gcc",
            abi_version = "unknown",
            abi_libc_version = "unknown",
            cxx_builtin_include_directories = [
                "/usr/include",
                "/usr/local/include",
                "/usr/include/x86_64-linux-gnu",
            ],
            tool_paths = [
                tool_path(name = "gcc", path = "/usr/bin/gcc"),
                tool_path(name = "ld", path = "/usr/bin/ld"),
                tool_path(name = "ar", path = "/usr/bin/ar"),
                tool_path(name = "cpp", path = "/usr/bin/cpp"),
                tool_path(name = "gcov", path = "/usr/bin/gcov"),
                tool_path(name = "nm", path = "/usr/bin/nm"),
                tool_path(name = "objdump", path = "/usr/bin/objdump"),
                tool_path(name = "strip", path = "/usr/bin/strip"),
            ],
        )

    llvm_mingw = "external/" + Label("@llvm_mingw").repo_name

    return cc_common.create_cc_toolchain_config_info(
        ctx = ctx,
        toolchain_identifier = "llvm_mingw_windows_x86_64",
        host_system_name = "windows",
        target_system_name = "x86_64-w64-mingw32",
        target_cpu = "x86_64",
        target_libc = "mingw",
        compiler = "clang",
        abi_version = "unknown",
        abi_libc_version = "unknown",
        artifact_name_patterns = [
            artifact_name_pattern(
                category_name = "executable",
                prefix = "",
                extension = ".exe",
            ),
        ],
        cxx_builtin_include_directories = [
            llvm_mingw + "/lib/clang/23/include",
            llvm_mingw + "/include",
            llvm_mingw + "/x86_64-w64-mingw32/include",
            llvm_mingw + "/include/c++/v1",
        ],
        features = [
            feature(
                name = "no_canonical_prefixes",
                enabled = True,
                flag_sets = [
                    flag_set(
                        actions = [ACTION_NAMES.c_compile],
                        flag_groups = [
                            flag_group(flags = ["-no-canonical-prefixes"]),
                        ],
                    ),
                ],
            ),
        ],
        tool_paths = [
            tool_path(
                name = "gcc",
                path = llvm_mingw + "/bin/x86_64-w64-mingw32-clang.exe",
            ),
            tool_path(
                name = "ld",
                path = llvm_mingw + "/bin/x86_64-w64-mingw32-clang.exe",
            ),
            tool_path(
                name = "ar",
                path = llvm_mingw + "/bin/llvm-ar.exe",
            ),
            tool_path(
                name = "cpp",
                path = llvm_mingw + "/bin/clang.exe",
            ),
            tool_path(
                name = "gcov",
                path = llvm_mingw + "/bin/llvm-cov.exe",
            ),
            tool_path(
                name = "nm",
                path = llvm_mingw + "/bin/llvm-nm.exe",
            ),
            tool_path(
                name = "objdump",
                path = llvm_mingw + "/bin/llvm-objdump.exe",
            ),
            tool_path(
                name = "strip",
                path = llvm_mingw + "/bin/llvm-strip.exe",
            ),
        ],
    )

cc_toolchain_config = rule(
    implementation = _impl,
    attrs = {
        "linux_local": attr.bool(default = False),
    },
    provides = [CcToolchainConfigInfo],
)
