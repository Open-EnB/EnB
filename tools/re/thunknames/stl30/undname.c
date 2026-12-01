/* Reads decorated names, one per line; prints "decorated<TAB>undecorated" (UnDecorateSymbolName, full form). */
#include <windows.h>
#include <imagehlp.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    static char line[8192], out[16384];
    while (fgets(line, sizeof line, stdin)) {
        size_t n = strlen(line);
        while (n && (line[n - 1] == '\n' || line[n - 1] == '\r')) line[--n] = 0;
        if (!n) continue;
        if (!UnDecorateSymbolName(line, out, sizeof out, UNDNAME_COMPLETE)) strcpy(out, "?");
        printf("%s\t%s\n", line, out);
    }
    return 0;
}
