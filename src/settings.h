#include <stdlib.h>
#include <wchar.h>
#include <wctype.h>
#include <math.h>
#include <errno.h>
/* *valid: 1 = in range, -1 = number out of range (clamped to low/high), 0 = not a number (fallback). */
static float parse_setting(const wchar_t *text, double low, double high, float fallback, int *valid) {
 wchar_t *end;
 errno=0;
 double value=wcstod(text,&end);
 *valid=0;
 if(end==text || errno==ERANGE || !isfinite(value))return fallback;
 while(iswspace(*end))end++;
 if(*end)return fallback;
 *valid=value<low || value>high ? -1 : 1;
 return (float)(value<low ? low : value>high ? high : value);
}
