#include <stdio.h>
#include <windows.h>
#include <tlhelp32.h>
#include <conio.h>

FILETIME prevIdleTime;
FILETIME prevKernelTime;
FILETIME prevUserTime;

double getCPUUsage() {

    FILETIME idleTime, kernelTime, userTime;

    GetSystemTimes(&idleTime, &kernelTime, &userTime);

    ULONGLONG idle =
        (*(ULONGLONG*)&idleTime) -
        (*(ULONGLONG*)&prevIdleTime);

    ULONGLONG kernel =
        (*(ULONGLONG*)&kernelTime) -
        (*(ULONGLONG*)&prevKernelTime);

    ULONGLONG user =
        (*(ULONGLONG*)&userTime) -
        (*(ULONGLONG*)&prevUserTime);

    ULONGLONG total = kernel + user;

    double cpuUsage =
        (double)(total - idle) * 100.0 / total;

    prevIdleTime = idleTime;
    prevKernelTime = kernelTime;
    prevUserTime = userTime;

    return cpuUsage;
}

void setColor(int color) {

    SetConsoleTextAttribute(
        GetStdHandle(STD_OUTPUT_HANDLE),
        color
    );
}

void showHeader(double cpu,
                DWORDLONG usedRAM,
                DWORDLONG totalRAM) {

    setColor(11);

    printf("============================================\n");
    printf("          WINDOWS TASK MANAGER              \n");
    printf("============================================\n\n");

    setColor(10);

    printf("CPU Usage : %.2f %%\n", cpu);

    printf("RAM Usage : %lld MB / %lld MB\n\n",
           usedRAM,
           totalRAM);

    setColor(14);

    printf("[K] Kill Process   [Q] Quit\n\n");

    setColor(15);
}

void listProcesses() {

    PROCESSENTRY32 process;

    process.dwSize = sizeof(PROCESSENTRY32);

    HANDLE snapshot =
        CreateToolhelp32Snapshot(
            TH32CS_SNAPPROCESS,
            0
        );

    if(Process32First(snapshot, &process)) {

        printf("%-10s %-30s\n",
               "PID",
               "PROCESS");

        printf("============================================\n");

        int count = 0;

        do {

            printf("%-10lu %-30s\n",
                   process.th32ProcessID,
                   process.szExeFile);

            count++;

        } while(Process32Next(snapshot, &process)
                && count < 20);
    }

    CloseHandle(snapshot);
}

void killProcess(DWORD pid) {

    HANDLE hProcess =
        OpenProcess(
            PROCESS_TERMINATE,
            FALSE,
            pid
        );

    if(hProcess == NULL) {

        setColor(12);

        printf("\nImpossible de tuer le processus.");

        setColor(15);

        Sleep(2000);

        return;
    }

    TerminateProcess(hProcess, 0);

    CloseHandle(hProcess);

    setColor(10);

    printf("\nProcessus %lu termine avec succes.",
           pid);

    setColor(15);

    Sleep(2000);
}

int main() {

    MEMORYSTATUSEX memInfo;

    memInfo.dwLength = sizeof(memInfo);

    GetSystemTimes(
        &prevIdleTime,
        &prevKernelTime,
        &prevUserTime
    );

    while(1) {

        system("cls");

        GlobalMemoryStatusEx(&memInfo);

        DWORDLONG totalRAM =
            memInfo.ullTotalPhys / (1024 * 1024);

        DWORDLONG usedRAM =
            (memInfo.ullTotalPhys -
             memInfo.ullAvailPhys)
            / (1024 * 1024);

        double cpu = getCPUUsage();

        showHeader(cpu, usedRAM, totalRAM);

        listProcesses();

        if(_kbhit()) {

            char key = _getch();

            if(key == 'q' || key == 'Q') {
                break;
            }

            if(key == 'k' || key == 'K') {

                DWORD pid;

                printf("\n\nPID a tuer : ");
                scanf("%lu", &pid);

                killProcess(pid);
            }
        }

        Sleep(1000);
    }

    return 0;
}