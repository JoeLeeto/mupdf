//
// Created by DELL on 2025/4/25.
//
#ifndef STACK_UTIL_H
#define STACK_UTIL_H
// Android NDK提供了unwind.h头文件，其中定义了Unwind相关函数，可以用于获取任意线程的堆栈信息。
#include <unwind.h>
#include <dlfcn.h>
#include <stdio.h>
#include <android/log.h>

typedef struct {
    void** current;
    void** end;
}BacktraceState;

_Unwind_Reason_Code unwind_callback(struct _Unwind_Context* context, void* arg) {
    BacktraceState* state = (BacktraceState *)arg;
    uintptr_t pc = _Unwind_GetIP(context);
    if (pc) {
        if (state->current == state->end) {
            return _URC_END_OF_STACK;
        } else {
            *state->current++ = (void *)(pc);
        }
    }
    return _URC_NO_REASON;
}

void capture_backtrace(void** buffer, int max) {
    BacktraceState state = {buffer, buffer + max};
    // 获取堆栈信息
    _Unwind_Backtrace(unwind_callback, &state);
}

void print_backtrace(void** buffer, int count) {
    for (int idx = 0; idx < count; ++idx) {
        const void* addr = buffer[idx];
        const char* symbol = "";

        Dl_info info;
        // 对于Android系统，不能直接使用backtrace_symbols函数，因为它在Android Bionic libc中没有实现。
        // 但是，我们可以使用dladdr函数替代backtrace_symbols来获取符号信息。
        // 使用dladdr函数获取到函数所在的SO库的基地址（info.dli_fbase），然后计算出函数的相对地址（relative_addr）。
        // 然后在打印堆栈信息时，同时打印出函数的相对地址。
        if (dladdr(addr, &info) && info.dli_sname) {
            // 函数名
            symbol = info.dli_sname;
        }

        // 计算相对地址
        void* relative_addr = (void*)((uintptr_t)(addr) - (uintptr_t)(info.dli_fbase));

        //printf("%-3d %p %s (relative addr: %p)\n", idx, addr, symbol, relative_addr);
        __android_log_print(ANDROID_LOG_ERROR, "xzc", "%-3d %p %s (relative addr: %p)\n", idx, addr, symbol, relative_addr);
    }
}

int main() {
    const int max_frames = 128;
    void* buffer[max_frames];

    capture_backtrace(buffer, max_frames);
    print_backtrace(buffer, max_frames);

    return 0;
}

#endif
