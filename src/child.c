#include <windows.h>
#include <stdio.h>
#include <string.h>

#define MMF_SIZE 1024

int main(int argc, char** argv){
    if (argc < 3) return 1;

    char* filename = argv[1];
    int id = atoi(argv[2]);

    HANDLE mmf = OpenFileMapping(FILE_MAP_READ, FALSE, "MMF_LAB3");
    char* mem = (char*)MapViewOfFile(mmf, FILE_MAP_READ, 0, 0, MMF_SIZE);

    char evName[32];
    sprintf(evName, "EV_WRITE_%d", id);
    HANDLE ev = OpenEventA(SYNCHRONIZE, FALSE, evName);

    FILE* out = fopen(filename, "w");

    while (1){
        WaitForSingleObject(ev, INFINITE);

        if (mem[0] == 0) break;

        fprintf(out, "%s\n", mem);
        fflush(out);
    }

    fclose(out);
    
    return 0;
}