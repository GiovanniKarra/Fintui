#include <stdio.h>
#include <string.h>
#include "fin.h"
#include "list.h"


bool filter_entry(const entry_filter_t* filter, const entry_t *entr) {
	return (strncmp(filter->detail_filter, entr->detail, strlen(filter->detail_filter))
		|| strncmp(filter->type_filter, entr->type, strlen(filter->type_filter)));
}

void get_flux_per_day(const list_t *entries, const entry_filter_t *filter, anal_res_t *res) {
	time_t now;
	time(&now);
	time_t oldest = now;
	float sum = 0.0;

	for (size_t i = 0; i < entries->len; i++) {
		entry_t *curr = list_get(entries, i);
		if (filter_entry(filter, curr)) continue;

		if (curr->date < oldest) oldest = curr->date;

		sum += curr->flux;
	}

	time_t duration = now-oldest;
	float avg = sum/duration*3600*24;

	res->total_flux = sum;
	res->per_day = avg;
	res->per_week = avg*7;
	res->per_month = avg*30;
}
