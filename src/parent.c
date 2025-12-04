#include <windows.h>
#include <stdio.h>
#include <string.h>

#define BUF 512
#define MMF_SIZE 1024


int main(){
    srand(GetTickCount());

    char f1[BUF], f2[BUF], line[BUF];

    printf("File 1: "); fgets(f1, BUF, stdin); f1[strcspn(f1, "\n")] = 0;
    printf("File 2: "); fgets(f2, BUF, stdin); f2[strcspn(f2, "\n")] = 0;

    HANDLE mmf = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, MMF_SIZE, "MMF_LAB3");
    char* mem = (char*)MapViewOfFile(mmf, FILE_MAP_WRITE, 0, 0, MMF_SIZE);

    HANDLE ev1 = CreateEventA(NULL, FALSE, FALSE, "EV_WRITE_1");
    HANDLE ev2 = CreateEventA(NULL, FALSE, FALSE, "EV_WRITE_2");

    PROCESS_INFORMATION p1, p2;
    STARTUPINFOA si = { sizeof(si) };

    char cmd1[BUF], cmd2[BUF];
    sprintf(cmd1, "child.exe \"%s\" 1", f1);
    sprintf(cmd2, "child.exe \"%s\" 2", f2);

    CreateProcessA(NULL, cmd1, NULL, NULL, FALSE, 0, NULL, NULL, &si, &p1);
    CreateProcessA(NULL, cmd2, NULL, NULL, FALSE, 0, NULL, NULL, &si, &p2);

    while (1){
        if (!fgets(line, BUF, stdin)) break;
        line[strcspn(line, "\n")] = 0;

        strcpy(mem, line);

        if (rand() % 100 < 80)
            SetEvent(ev1);
        else
            SetEvent(ev2);
    }

    mem[0] = 0;
    SetEvent(ev1);
    SetEvent(ev2);

    WaitForSingleObject(p1.hProcess, INFINITE);
    WaitForSingleObject(p2.hProcess, INFINITE);

    return 0;
}