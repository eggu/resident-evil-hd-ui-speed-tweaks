#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "settings.h"
#include "typewriter.h"
#include "auto_confirm.h"
#include "patches.h"
#include "stubs.h"
/* UI timers count 30 Hz frames: the frame delta is the main delta divided by (fps/30). */
#define FRAMES_PER_SECOND 30.0f
#define STUB_PAGE 4096
_Static_assert(PATCH_COUNT*STUB_SIZE<=STUB_PAGE,"Stub page too small");
static float wait_seconds=0.3f, notice_seconds=0.3f, fade_speed=2.0f, event_fade_speed=1.0f;
static int skip_typewriter_intro=1, auto_confirm=1, skip_intro=1, skip_press_start=1;
static float auto_confirm_seconds=0.2f;
typedef const char *(__attribute__((thiscall)) *lookup_text)(void *,DWORD);
typedef char (__attribute__((thiscall)) *door_message)(void *,DWORD);
#define LOOKUP_TEXT ((lookup_text)0x4763c0)
#define DOOR_MESSAGE ((door_message)0x4f64e0)
/* Typewriter: while cDoor message 57/58 opens, its text lookup returns only the last page. */
static DWORD typewriter_id;
static char __attribute__((fastcall)) typewriter_message(void *ui, void *unused, DWORD id) {
 (void)unused;
 typewriter_id=id;
 char shown=DOOR_MESSAGE(ui,id);
 typewriter_id=0;
 return shown;
}
static const char * __attribute__((fastcall)) typewriter_text(void *messages, void *unused, DWORD id) {
 (void)unused;
 const char *text=LOOKUP_TEXT(messages,id);
 return text && typewriter_id && id==typewriter_id?last_page(text):text;
}
/* Data-access icon notice: report the OK button as clicked once it has been ready long enough. */
static struct notice_timer icon_notice;
static char __attribute__((fastcall)) icon_notice_clicked(void *notice) {
 char clicked=((char (__attribute__((thiscall)) *)(void *))0x51d130)(notice);
 if(clicked || !auto_confirm)return clicked;
 return (char)auto_click(&icon_notice,notice,GetTickCount(),(uint32_t)(auto_confirm_seconds*1000.0f+0.5f));
}
/* Title GUI state 2 waits for any key; state 3 counts +0x258 down, then 5 enters the menu. */
static void __attribute__((fastcall)) title_any_key(BYTE *title) {
 ((void (__attribute__((thiscall)) *)(BYTE *))0x532c90)(title);
 if(skip_press_start && *(DWORD *)(title+0x250)==2){*(float *)(title+0x258)=0;*(DWORD *)(title+0x250)=3;}
}
static void note(const char *s) {
 HANDLE h=CreateFileA("RE1HD.UISpeedTweaks.log",FILE_APPEND_DATA,FILE_SHARE_READ|FILE_SHARE_WRITE,NULL,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
 if(h!=INVALID_HANDLE_VALUE){DWORD written;WriteFile(h,s,(DWORD)strlen(s),&written,NULL);CloseHandle(h);}
}
#ifdef FADE_LOG
/* Debug build only (build.py --debug): one line per screen fade. */
static void __attribute__((cdecl,force_align_arg_pointer)) fade_log(uint32_t caller, float original, float result) {
 const char *group=caller-TITLE_FADES_LO<TITLE_FADES_HI-TITLE_FADES_LO || caller-MENU_FADES_LO<MENU_FADES_HI-MENU_FADES_LO ? "menu"
  : caller-DOOR_FADES_LO<DOOR_FADES_HI-DOOR_FADES_LO ? "door" : caller-EVENT_FADES_LO<EVENT_FADES_HI-EVENT_FADES_LO ? "event" : "other";
 char line[96];
 snprintf(line,sizeof(line),"Fade %s caller=%08lx frames %.6g -> %.6g\r\n",group,(unsigned long)caller,(double)original,(double)result);
 note(line);
}
#define FADE_LOGGER ((uint32_t)(ULONG_PTR)fade_log)
#else
#define FADE_LOGGER 0u
#endif
static float read_float(const wchar_t *ini, const wchar_t *section, const wchar_t *key, const wchar_t *fallback_text,
                        double low, double high, float fallback) {
 wchar_t value[128];int valid;
 GetPrivateProfileStringW(section,key,fallback_text,value,128,ini);
 float result=parse_setting(value,low,high,fallback,&valid);
 char line[96];
 if(!valid){snprintf(line,sizeof(line),"Invalid %ls; using %ls.\r\n",key,fallback_text);note(line);}
 if(valid<0){snprintf(line,sizeof(line),"%ls out of range; using %.6g.\r\n",key,(double)result);note(line);}
 return result;
}
static int read_flag(const wchar_t *ini, const wchar_t *section, const wchar_t *key) {
 wchar_t value[16];
 GetPrivateProfileStringW(section,key,L"1",value,16,ini);
 int on=wcscmp(value,L"0")!=0;
 if(on && wcscmp(value,L"1")){char line[96];snprintf(line,sizeof(line),"Invalid %ls; using 1.\r\n",key);note(line);}
 return on;
}
static void read_settings(HMODULE module) {
 wchar_t ini[32768], value[128];
 DWORD length=GetModuleFileNameW(module,ini,32768);
 wchar_t *dot=length && length<32768?wcsrchr(ini,L'.'):NULL;
 if(!dot || dot-ini>32763){note("INI path unavailable; using defaults.\r\n");return;}
 wcscpy(dot,L".ini");
 wait_seconds=read_float(ini,L"Timing",L"WaitSeconds",L"0.3",0,30,0.3f);
 fade_speed=read_float(ini,L"Timing",L"FadeSpeed",L"2.0",0.1,20,2);
 event_fade_speed=read_float(ini,L"Timing",L"EventFadeSpeed",L"1.0",0.1,8,1);
 notice_seconds=read_float(ini,L"Notices",L"NoticeSeconds",L"0.3",0,30,0.3f);
 GetPrivateProfileStringW(L"Notices",L"AutoConfirm",L"1",value,128,ini);
 auto_confirm=wcscmp(value,L"0")!=0;
 if(auto_confirm && wcscmp(value,L"1"))note("Invalid AutoConfirm; using 1.\r\n");
 auto_confirm_seconds=read_float(ini,L"Notices",L"AutoConfirmSeconds",L"0.2",0,3,0.2f);
 skip_intro=read_flag(ini,L"Startup",L"SkipIntro");
 skip_press_start=read_flag(ini,L"Startup",L"SkipPressStart");
 GetPrivateProfileStringW(L"Typewriter",L"SkipTypewriterMessage",L"1",value,128,ini);
 skip_typewriter_intro=wcscmp(value,L"0")!=0;
 if(skip_typewriter_intro && wcscmp(value,L"1"))note("Invalid SkipTypewriterMessage; using 1.\r\n");
}
static int readable(DWORD at, SIZE_T size) {
 MEMORY_BASIC_INFORMATION m;
 for(DWORD p=at;p<at+size;p=(DWORD)(ULONG_PTR)m.BaseAddress+(DWORD)m.RegionSize)
  if(!VirtualQuery((void *)(ULONG_PTR)p,&m,sizeof(m)) || m.State!=MEM_COMMIT || (m.Protect&(PAGE_GUARD|PAGE_NOACCESS)))return 0;
 return 1;
}
/* First patch whose original instruction is not in place, or PATCH_COUNT when all match. */
static unsigned first_mismatch(void) {
 for(unsigned i=0;i<PATCH_COUNT;i++)
  if(!readable(patches[i].at,patches[i].size) || memcmp((void *)(ULONG_PTR)patches[i].at,patches[i].before,patches[i].size))return i;
 return PATCH_COUNT;
}
/* The Steam stub decrypts the code after the loader runs: wait until every guard matches on two polls in a row. */
static int wait_for_code(void) {
 unsigned matched=0, last=0;
 for(int tick=0;tick<2400;tick++,Sleep(50)){
  last=first_mismatch();
  matched=last==PATCH_COUNT?matched+1:0;
  if(matched==2)return 1;
 }
 char line[96];snprintf(line,sizeof(line),"Instruction guard failed at 0x%lx; no patches applied.\r\n",(unsigned long)patches[last].at);
 note(line);
 return 0;
}
static void set_float(BYTE *after, const struct patch *p, float value) {
 memcpy(after,p->before,p->size);
 memcpy(after+p->size-4,&value,4);
}
static void set_call(BYTE *after, const struct patch *p, void *callback) {
 DWORD delta=(DWORD)(ULONG_PTR)callback-p->at-5;
 after[0]=0xe8;memcpy(after+1,&delta,4);
}
/* Builds each replacement; returns the stub count, or -1 if nothing changes. */
static int prepare(BYTE after[PATCH_COUNT][10], BYTE *stubs) {
 int stub_count=0;
 /* Zero frames turns off a notice's auto-close; keep it above zero so it still closes. */
 float wait=wait_seconds*FRAMES_PER_SECOND, notice=notice_seconds>0?notice_seconds*FRAMES_PER_SECOND:0.03f;
 for(unsigned i=0;i<PATCH_COUNT;i++){
  const struct patch *p=&patches[i];
  memcpy(after[i],p->before,p->size);
  switch(p->kind){
  case WAIT: set_float(after[i],p,wait);break;
  case NOTICE: set_float(after[i],p,notice);break;
  case FADE: {
   BYTE *stub=stubs+STUB_SIZE*stub_count++;
   write_fade_stub(stub,(uint32_t)(ULONG_PTR)stub,p->at,p->before,(uint32_t)(ULONG_PTR)&fade_speed,(uint32_t)(ULONG_PTR)&event_fade_speed,FADE_LOGGER,after[i]);
   break;}
  case TYPEWRITER_CALL: if(skip_typewriter_intro)set_call(after[i],p,(void *)&typewriter_message);break;
  case TYPEWRITER_TEXT: if(skip_typewriter_intro)set_call(after[i],p,(void *)&typewriter_text);break;
  case AUTO_CONFIRM: if(auto_confirm)set_call(after[i],p,(void *)&icon_notice_clicked);break;
  case SKIP_INTRO: if(skip_intro){const BYTE state2[]={0xb8,2,0,0,0,0x90};memcpy(after[i],state2,6);}break;
  case PRESS_START: if(skip_press_start)set_call(after[i],p,(void *)&title_any_key);break;
  case PRESS_START_ANIM: if(skip_press_start)memset(after[i],0x90,p->size);break;
  }
 }
 return stub_count;
}
static int write_patches(BYTE after[PATCH_COUNT][10]) {
 DWORD old[PATCH_COUNT];unsigned count=0;
 for(;count<PATCH_COUNT;count++)if(!VirtualProtect((void *)(ULONG_PTR)patches[count].at,patches[count].size,PAGE_EXECUTE_READWRITE,&old[count]))break;
 if(count==PATCH_COUNT)
  for(unsigned i=0;i<PATCH_COUNT;i++)memcpy((void *)(ULONG_PTR)patches[i].at,after[i],patches[i].size);
 /* Several patches share a page: restore protections in reverse order. */
 for(unsigned i=count;i>0;i--){DWORD tmp;VirtualProtect((void *)(ULONG_PTR)patches[i-1].at,patches[i-1].size,old[i-1],&tmp);}
 FlushInstructionCache(GetCurrentProcess(),NULL,0);
 return count==PATCH_COUNT;
}
static DWORD WINAPI apply(void *module) {
 read_settings((HMODULE)module);
 if((ULONG_PTR)GetModuleHandleA(NULL)!=0x400000){note("Unsupported image base; skipped.\r\n");return 0;}
 if(!wait_for_code())return 0;
 BYTE *stubs=VirtualAlloc(NULL,STUB_PAGE,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE);
 if(!stubs){note("Stub allocation failed; skipped.\r\n");return 0;}
 BYTE after[PATCH_COUNT][10];
 int stub_count=prepare(after,stubs);
 DWORD previous;
 if(!VirtualProtect(stubs,STUB_PAGE,PAGE_EXECUTE_READ,&previous)){VirtualFree(stubs,0,MEM_RELEASE);note("Stub protection failed; skipped.\r\n");return 0;}
 FlushInstructionCache(GetCurrentProcess(),stubs,STUB_PAGE);
 if(!write_patches(after)){VirtualFree(stubs,0,MEM_RELEASE);note("Protection failed; no patches applied.\r\n");return 0;}
 char message[400];
 snprintf(message,sizeof(message),"Applied %u guarded patches (%d stubs); WaitSeconds=%.6g NoticeSeconds=%.6g FadeSpeed=%.6g EventFadeSpeed=%.6g SkipTypewriterMessage=%d AutoConfirm=%d AutoConfirmSeconds=%.6g SkipIntro=%d SkipPressStart=%d; storage checks preserved.\r\n",
  (unsigned)PATCH_COUNT,stub_count,(double)wait_seconds,(double)notice_seconds,(double)fade_speed,(double)event_fade_speed,skip_typewriter_intro,auto_confirm,(double)auto_confirm_seconds,skip_intro,skip_press_start);
 note(message);
 return 0;
}
BOOL WINAPI DllMain(HINSTANCE dll,DWORD reason,LPVOID reserved) {
 (void)reserved;
 if(reason==DLL_PROCESS_ATTACH){DisableThreadLibraryCalls(dll);HANDLE t=CreateThread(NULL,0,apply,dll,0,NULL);if(t)CloseHandle(t);}
 return TRUE;
}
