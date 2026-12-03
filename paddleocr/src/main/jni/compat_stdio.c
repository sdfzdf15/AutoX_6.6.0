/*
 * 兼容旧预编译静态库(随 ncnn 发布的 glslang)对 stdout/stderr/stdin 全局符号的引用。
 *
 * 背景：NDK r27 起不再从 libc 导出 stdin/stdout/stderr 符号(头文件改为宏/内联访问)，
 * 但 ncnn 预编译包里的 libglslang.a 是用更老 NDK 编译的，仍引用这些全局符号，
 * 在 --no-undefined 下链接失败。实际设备上的系统 libc 仍导出这些符号(ABI 兼容)，
 * 因此这里定义符号并在库加载时通过 fdopen 绑定到标准流，行为与系统一致。
 */
#include <stdio.h>

#undef stdin
#undef stdout
#undef stderr

FILE *stdin = NULL;
FILE *stdout = NULL;
FILE *stderr = NULL;

__attribute__((constructor))
static void compat_stdio_init(void) {
    if (stdin == NULL)  stdin  = fdopen(0, "r");
    if (stdout == NULL) stdout = fdopen(1, "w");
    if (stderr == NULL) stderr = fdopen(2, "w");
}
