#include <stdint.h>
#include <string.h>
#define STUB_SIZE 96
/* Fade callers by code range:
   - menu: the title flow (aStartup/aTitle states) and the uBhdGUI_* / uBhdPrimUI_* screens -> FadeSpeed;
   - room events: uEventSce3 .. uEventThunder (uEventR*, all 205 event fade calls) -> EventFadeSpeed,
     capped at 8 because faster event fades were reported to skip scripted spawns (first zombie, whistle dogs);
   - everything else (cutscenes, death scene, room control, game flow) keeps the original speed. */
#define TITLE_FADES_LO 0x466d70u
#define TITLE_FADES_HI 0x469180u
#define MENU_FADES_LO 0x5159a0u
#define MENU_FADES_HI 0x55c510u
#define EVENT_FADES_LO 0x5f6f30u
#define EVENT_FADES_HI 0x66aad0u
/* At the setter entry, every fade wrapper (0x4f9b50/0x4f9bd0/0x4f9c50) has pushed esi, edi and five
   arguments, so [esp+0x20] is the wrapper's return address, i.e. the original caller. eax is free here
   (the setter overwrites it before use).
   Fade entry: original "movss xmmN,[esp+4]" (duration); divss xmmN by the speed for the caller's range;
   then jmp back. Addresses are explicitly 32-bit so host checks emit the actual x86 bytes. */
static size_t put32(BYTE *stub, size_t used, uint32_t value) {memcpy(stub+used,&value,4);return used+4;}
static size_t range_check(BYTE *stub, size_t used, uint32_t step, uint32_t length, BYTE jump, BYTE distance) {
 stub[used++]=0x2d;used=put32(stub,used,step);    /* sub eax,step (eax becomes caller-lo) */
 stub[used++]=0x3d;used=put32(stub,used,length);  /* cmp eax,length */
 stub[used++]=jump;stub[used++]=distance;
 return used;
}
static size_t divide(BYTE *stub, size_t used, const BYTE *before, uint32_t speed) {
 const BYTE op[]={0xf3,0x0f,0x5e,(BYTE)((before[3]&0x38)|5)}; /* divss xmmN,[speed] */
 memcpy(stub+used,op,4);
 return put32(stub,used+4,speed);
}
static size_t write_fade_stub(BYTE *stub, uint32_t address, uint32_t at, const BYTE *before, uint32_t speed,
                              uint32_t event_speed, BYTE *after) {
 enum {JB=0x72, JAE=0x73, CHECK=12, DIVIDE=8, SHORT_JMP=2};
 size_t used=6;
 memcpy(stub,before,6);
 const BYTE caller[]={0x8b,0x44,0x24,0x20};       /* mov eax,[esp+0x20] */
 memcpy(stub+used,caller,4);used+=4;
 used=range_check(stub,used,TITLE_FADES_LO,TITLE_FADES_HI-TITLE_FADES_LO,JB,2*CHECK+DIVIDE+SHORT_JMP);
 used=range_check(stub,used,MENU_FADES_LO-TITLE_FADES_LO,MENU_FADES_HI-MENU_FADES_LO,JB,CHECK+DIVIDE+SHORT_JMP);
 used=range_check(stub,used,EVENT_FADES_LO-MENU_FADES_LO,EVENT_FADES_HI-EVENT_FADES_LO,JAE,DIVIDE+SHORT_JMP+DIVIDE);
 used=divide(stub,used,before,event_speed);
 stub[used++]=0xeb;stub[used++]=DIVIDE;           /* jmp back */
 used=divide(stub,used,before,speed);             /* menu */
 stub[used++]=0xe9;                               /* back */
 used=put32(stub,used,at+6-(address+(uint32_t)used+4));
 after[0]=0xe9;put32(after,1,address-at-5);after[5]=0x90;
 return used;
}
