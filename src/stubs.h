#include <stdint.h>
#include <string.h>
#define STUB_SIZE 32
/* Fade entry: original "movss xmmN,[esp+4]" (duration), then divss xmmN,[speed], then jmp back.
   Addresses are explicitly 32-bit so host checks emit the actual x86 bytes. */
static size_t write_fade_stub(BYTE *stub, uint32_t address, uint32_t at, const BYTE *before, uint32_t speed, BYTE *after) {
 size_t used=6;
 memcpy(stub,before,6);
 const BYTE divide[]={0xf3,0x0f,0x5e,(BYTE)((before[3]&0x38)|5)};
 memcpy(stub+used,divide,4);used+=4;
 memcpy(stub+used,&speed,4);used+=4;
 stub[used++]=0xe9;
 uint32_t delta=at+6-(address+(uint32_t)used+4);
 memcpy(stub+used,&delta,4);used+=4;
 after[0]=0xe9;delta=address-at-5;
 memcpy(after+1,&delta,4);after[5]=0x90;
 return used;
}
