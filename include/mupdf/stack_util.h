//
// Created by DELL on 2025/4/25.
//
#ifndef STACK_UTIL_H
#define STACK_UTIL_H
#ifdef __cplusplus
extern "C" {
#endif

// Android NDK提供了unwind.h头文件，其中定义了Unwind相关函数，可以用于获取任意线程的堆栈信息。
#include <unwind.h>
#include <dlfcn.h>
#include <stdio.h>
#include <android/log.h>

typedef struct {
    void** current;
    void** end;
}BacktraceState;

 _Unwind_Reason_Code unwind_callback(struct _Unwind_Context* context, void* arg);

 void capture_backtrace(void** buffer, int max);

 void print_backtrace(void** buffer, int count);

#ifdef __cplusplus
}
#endif

#endif
