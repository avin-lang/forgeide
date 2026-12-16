#include "desktop.h"
#include <objc/message.h>
#include <objc/runtime.h>
#include <limits.h>
#include <string.h>

// Avin compiles package sources as C. Keep the AppKit selectors and their
// exact argument types here. Both entry points run on SDL's main thread.
static id get(id obj, const char *name) {
    return ((id (*)(id, SEL))objc_msgSend)(obj, sel_registerName(name));
}
static id string(const char *s) {
    return ((id (*)(id,SEL,const char *))objc_msgSend)((id)objc_getClass("NSString"),sel_registerName("stringWithUTF8String:"),s);
}
static void flag(id obj, const char *name, BOOL value) {
    ((void (*)(id,SEL,BOOL))objc_msgSend)(obj,sel_registerName(name),value);
}
static void drain(id pool) {
    ((void (*)(id,SEL))objc_msgSend)(pool,sel_registerName("drain"));
}

const char *forge_choose(const char *root) {
    static char path[PATH_MAX];
    path[0] = 0;
    id pool = get((id)objc_getClass("NSAutoreleasePool"), "new");
    id panel = get((id)objc_getClass("NSOpenPanel"), "openPanel");
    flag(panel,"setCanChooseFiles:",YES);
    flag(panel,"setCanChooseDirectories:",YES);
    flag(panel,"setAllowsMultipleSelection:",NO);
    if (*root) {
        id url = ((id (*)(id,SEL,id))objc_msgSend)((id)objc_getClass("NSURL"),sel_registerName("fileURLWithPath:"),string(root));
        ((void (*)(id,SEL,id))objc_msgSend)(panel,sel_registerName("setDirectoryURL:"),url);
    }
    long response = ((long (*)(id,SEL))objc_msgSend)(panel,sel_registerName("runModal"));
    if (response == 1) {
        id url = get(panel,"URL");
        const char *s = ((const char *(*)(id,SEL))objc_msgSend)(url,sel_registerName("fileSystemRepresentation"));
        if (s && strlen(s) < sizeof path) strcpy(path,s);
    }
    drain(pool);
    return path;
}

int forge_terminal(const char *root) {
    id pool = get((id)objc_getClass("NSAutoreleasePool"), "new");
    id ws = get((id)objc_getClass("NSWorkspace"), "sharedWorkspace");
    id dir = *root ? string(root) : get(get((id)objc_getClass("NSFileManager"),"defaultManager"),"homeDirectoryForCurrentUser");
    if (!*root) dir = get(dir,"path");
    BOOL ok = ((BOOL (*)(id,SEL,id,id))objc_msgSend)(ws,sel_registerName("openFile:withApplication:"),dir,string("Terminal"));
    drain(pool);
    return ok;
}
