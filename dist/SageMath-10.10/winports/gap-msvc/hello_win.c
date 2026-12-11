#include "gap_all.h"

static Obj FuncHELLO_WORLD(Obj self)
{
    Pr("Hello World! WinDynLoad\n", 0, 0);
    return True;
}

static StructGVarFunc GVarFuncs[] = {
    GVAR_FUNC(HELLO_WORLD, 0, "hello world"),
    { 0, 0, 0, 0, 0 }
};

static Int InitKernel(StructInitInfo * module)
{
    InitGVarFuncsFromTable(GVarFuncs);
    return 0;
}

static Int InitLibrary(StructInitInfo * module)
{
    return 0;
}

static StructInitInfo module = {
    .type = MODULE_DYNAMIC,
    .name = "hello_win",
    .initKernel = InitKernel,
    .initLibrary = InitLibrary,
};

StructInitInfo * Init__Dynamic(void)
{
    return &module;
}
