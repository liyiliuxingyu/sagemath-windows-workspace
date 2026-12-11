#include <stdio.h>
#include <windows.h>

typedef void (*GAP_CallbackFunc)(void);
typedef void *Obj;

void GAP_Initialize(int argc, char **argv, GAP_CallbackFunc markBagsCallback,
                    GAP_CallbackFunc errorCallback, int handleSignals);
Obj GAP_EvalString(const char *cmd);

static LONG WINAPI MyFilter(EXCEPTION_POINTERS *ep)
{
    void *a = (void *)ep->ExceptionRecord->ExceptionAddress;
    MEMORY_BASIC_INFORMATION mbi;
    char path[512] = "?";
    HMODULE m = 0;
    if (VirtualQuery(a, &mbi, sizeof(mbi))) {
        m = (HMODULE)mbi.AllocationBase;
        GetModuleFileNameA(m, path, sizeof(path));
    }
    fprintf(stderr, "[HARNESS] EXC code=%08lx addr=%p module=%s base=%p rva=%llx",
            (unsigned long)ep->ExceptionRecord->ExceptionCode, a, path, (void *)m,
            (unsigned long long)((char *)a - (char *)m));
    fputc(10, stderr);
    fflush(stderr);
    return EXCEPTION_EXECUTE_HANDLER;
}

int main(int argc, char **argv)
{
    SetUnhandledExceptionFilter(MyFilter);
    if (argc > 1 && strcmp(argv[1], "chdir") == 0) {
        SetCurrentDirectoryA("D:/sn/winports/gap/runtime/opt/gap-4.16.1");
        fprintf(stderr, "[HARNESS] chdir to gap root\n");
    }
    char *args[] = {"sage", "-A", "-l",
                    "D:/sn/winports/gap/runtime/opt/gap-4.16.1",
                    "-m", "64m", "-q", "-E", "--nointeract",
                    "-x", "4096",
                    "D:/sn/sage-10.10/src/sage/libs/gap/sage.gaprc", 0};
    fprintf(stderr, "[HARNESS] before init\n");
    GAP_Initialize(12, args, 0, 0, 1);
    fprintf(stderr, "[HARNESS] init ok\n");
    Obj r = GAP_EvalString("1+2;");
    fprintf(stderr, "[HARNESS] eval ret=%p\n", r);
    fprintf(stderr, "[HARNESS] done\n");
    return 0;
}
