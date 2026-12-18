#include <Unit1.h>

extern int init_cnt, fan_total, init_fan_calls_10min, max_initfan_10min, max_initfan;
extern CRITICAL_SECTION cs;

void fanout() {
	EnterCriticalSection(&cs);
		++init_cnt;
		++fan_total;
		if (max_initfan_10min < init_cnt)
			max_initfan_10min = init_cnt;

		if (max_initfan < init_cnt )
			max_initfan = init_cnt;

		++init_fan_calls_10min;
	LeaveCriticalSection(&cs);
}
