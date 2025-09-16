#ifndef _FIN_H
#define _FIN_H

#include <time.h>
#include <stdbool.h>
#include "list.h"

typedef struct {
	time_t date;
	float flux;
	char type[32];
	char detail[64];
} entry_t;

typedef struct {
	char type_filter[32];
	char detail_filter[64];
} entry_filter_t;

typedef struct {
	float total_flux;
	float per_day;
	float per_week;
	float per_month;
} anal_res_t;


bool filter_entry(const entry_filter_t*, const entry_t*);
void get_flux_per_day(const list_t*, const entry_filter_t*, anal_res_t*);

#endif
