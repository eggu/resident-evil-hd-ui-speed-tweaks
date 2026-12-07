#include <stdint.h>
/* Data-access icon notice (common_mes_pc 25/26, OK button), shown by the boot flow 0x467a60 state 2.
   While the notice is ready the flow advances on the decide button or when 0x51d130 (button click) returns 1.
   Report a click once the notice has been ready for `ms` milliseconds. A gap of over a second between calls
   means the notice was closed and shown again, so timing restarts. */
struct notice_timer { const void *notice; uint32_t since, last; };
static int auto_click(struct notice_timer *t, const void *notice, uint32_t now, uint32_t ms) {
 if(notice!=t->notice || now-t->last>1000){t->notice=notice;t->since=now;}
 t->last=now;
 if(now-t->since<ms)return 0;
 t->notice=0;
 return 1;
}
