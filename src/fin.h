#ifndef _FIN_H
#define _FIN_H

#include <time.h>
#include "list.h"

typedef struct {
	time_t date;
	float flux;
	char type[32];
	char detail[64];
} entry;

typedef struct {
	char type_filter[32];
	char detail_filter[64];
} entry_filter;


float get_flux_per_day(list*, entry_filter*);

#endif
