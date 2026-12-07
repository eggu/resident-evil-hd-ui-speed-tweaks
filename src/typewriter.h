#include <string.h>
/* Text after the last <PAGE> (the question page), without the line break that starts a page.
   Single-page text is returned unchanged. */
static const char *last_page(const char *text) {
 const char *page;
 int paged=0;
 while((page=strstr(text,"<PAGE>"))){text=page+6;paged=1;}
 if(paged && text[0]=='\r' && text[1]=='\n')text+=2;
 return text;
}
