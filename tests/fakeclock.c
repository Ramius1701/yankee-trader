/* fakeclock "YYYY-MM-DD HH:MM:SS" STEPMS PROGRAM [args]
   Runs PROGRAM with GetLocalTime answering a made-up clock.
   STEPMS > 0: every call moves the clock on by that much (repeatable runs).
   STEPMS = 0: the clock starts there and runs at normal speed.            */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef void (WINAPI *PGST)(LPFILETIME);
typedef BOOL (WINAPI *PF2S)(const FILETIME *,LPSYSTEMTIME);
typedef struct { LONGLONG base,step,start; PGST now; PF2S conv; } DATA;
#pragma runtime_checks("",off)
#pragma optimize("s",on)
__declspec(noinline) static void WINAPI stub(LPSYSTEMTIME out)
{
     volatile ULONGLONG where = 0x1122334455667788;    /* filled in below */
     DATA *d = (DATA *)where;
     FILETIME f; LONGLONG t;
     if (d->step) t = d->base + d->step * InterlockedIncrement64(&d->start);
     else { d->now(&f); t = *(LONGLONG *)&f - d->start + d->base; }
     *(LONGLONG *)&f = t; d->conv(&f,out);
}
__declspec(noinline) static void WINAPI stubend(LPSYSTEMTIME out) { out->wYear = 1; }
static BYTE *entry; static BYTE saved[2];
static int park(PROCESS_INFORMATION *pi)             /* run to the entry point, so kernel32 is there */
{
     CONTEXT x; BYTE *peb,*img; IMAGE_DOS_HEADER dh; IMAGE_NT_HEADERS64 nh; DWORD old; int i; BYTE spin[2] = {0xEB,0xFE};
     memset(&x,0,sizeof(x)); x.ContextFlags = CONTEXT_FULL;
     if (!GetThreadContext(pi->hThread,&x)) return 0;
     peb = (BYTE *)x.Rdx;
     if (!ReadProcessMemory(pi->hProcess,peb + 0x10,&img,8,NULL) || !ReadProcessMemory(pi->hProcess,img,&dh,sizeof(dh),NULL)
       || !ReadProcessMemory(pi->hProcess,img + dh.e_lfanew,&nh,sizeof(nh),NULL)) return 0;
     entry = img + nh.OptionalHeader.AddressOfEntryPoint;
     ReadProcessMemory(pi->hProcess,entry,saved,2,NULL);
     VirtualProtectEx(pi->hProcess,entry,2,PAGE_EXECUTE_READWRITE,&old);
     WriteProcessMemory(pi->hProcess,entry,spin,2,NULL); FlushInstructionCache(pi->hProcess,entry,2);
     ResumeThread(pi->hThread);
     for (i = 0 ; i < 5000 ; i++) {
          Sleep(1); SuspendThread(pi->hThread);
          memset(&x,0,sizeof(x)); x.ContextFlags = CONTEXT_CONTROL; GetThreadContext(pi->hThread,&x);
          if ((BYTE *)x.Rip == entry) {
               WriteProcessMemory(pi->hProcess,entry,saved,2,NULL); VirtualProtectEx(pi->hProcess,entry,2,old,&old);
               FlushInstructionCache(pi->hProcess,entry,2); return 1;
          }
          ResumeThread(pi->hThread);
     }
     return 0;
}
int main(int c,char **v)
{
     STARTUPINFOA si; PROCESS_INFORMATION pi; SYSTEMTIME st; DATA d; char line[2000]; int i;
     unsigned char code[512],jmp[12] = {0x48,0xB8}; SIZE_T n; BYTE *mem; void *fn; DWORD old,rc; HANDLE job;
     JOBOBJECT_EXTENDED_LIMIT_INFORMATION jl;
     HMODULE k = GetModuleHandleA("kernel32.dll");
     memset(&st,0,sizeof(st)); memset(&si,0,sizeof(si)); si.cb = sizeof(si); memset(&d,0,sizeof(d));
     if (c < 4 || sscanf(v[1],"%hu-%hu-%hu %hu:%hu:%hu",&st.wYear,&st.wMonth,&st.wDay,&st.wHour,&st.wMinute,&st.wSecond) != 6) return 99;
     SystemTimeToFileTime(&st,(FILETIME *)&d.base); d.step = *v[2] == 'f' ? 1 : atol(v[2]) * 10000LL; /* f: frozen */
     d.now = (PGST)GetProcAddress(k,"GetSystemTimeAsFileTime"); d.conv = (PF2S)GetProcAddress(k,"FileTimeToSystemTime");
     if (!d.step) GetSystemTimeAsFileTime((FILETIME *)&d.start);
     line[0] = 0;
     for (i = 3 ; i < c ; i++) { strcat(line,"\""); strcat(line,v[i]); strcat(line,"\" "); }
     job = CreateJobObjectA(NULL,NULL); memset(&jl,0,sizeof(jl));
     jl.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
     SetInformationJobObject(job,JobObjectExtendedLimitInformation,&jl,sizeof(jl));
     if (!CreateProcessA(NULL,line,NULL,NULL,TRUE,CREATE_SUSPENDED,NULL,NULL,&si,&pi)) { fprintf(stderr,"cannot start %s\n",line); return 98; }
     AssignProcessToJobObject(job,pi.hProcess);
     if (!park(&pi)) { TerminateProcess(pi.hProcess,1); fprintf(stderr,"cannot hold the program\n"); return 95; }
     mem = VirtualAllocEx(pi.hProcess,NULL,4096,MEM_COMMIT|MEM_RESERVE,PAGE_EXECUTE_READWRITE);
     n = (BYTE *)stubend - (BYTE *)stub; if (n == 0 || n > sizeof(code)) n = 256;
     memcpy(code,(void *)stub,n);
     for (i = 0 ; i < (int)n - 8 ; i++) if (*(unsigned long long *)(code + i) == 0x1122334455667788ULL) { *(void **)(code + i) = mem + 1024; break; }
     if (i >= (int)n - 8) { TerminateProcess(pi.hProcess,1); return 97; }
     WriteProcessMemory(pi.hProcess,mem,code,n,NULL); WriteProcessMemory(pi.hProcess,mem + 1024,&d,sizeof(d),NULL);
     fn = (void *)GetProcAddress(k,"GetLocalTime"); *(void **)(jmp + 2) = mem; jmp[10] = 0xFF; jmp[11] = 0xE0;
     VirtualProtectEx(pi.hProcess,fn,12,PAGE_EXECUTE_READWRITE,&old);
     if (!WriteProcessMemory(pi.hProcess,fn,jmp,12,NULL)) { TerminateProcess(pi.hProcess,1); return 96; }
     VirtualProtectEx(pi.hProcess,fn,12,old,&old); FlushInstructionCache(pi.hProcess,fn,12);
     ResumeThread(pi.hThread); WaitForSingleObject(pi.hProcess,INFINITE); GetExitCodeProcess(pi.hProcess,&rc); return (int)rc;
}
