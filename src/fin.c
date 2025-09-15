#include <string.h>
#include "fin.h"
#include "list.h"


float get_flux_per_day(list *entries, entry_filter *filter) {
	time_t now;
	time(&now);
	time_t oldest = now;
	float sum = 0.0;

	for (size_t i = 0; i < entries->len; i++) {
		entry *curr = list_get(entries, i);
		if (strncmp(filter->detail_filter, curr->detail, strlen(filter->detail_filter))
			|| strncmp(filter->type_filter, curr->type, strlen(filter->type_filter))) continue;

		time_t t;
		time(&t);
		if (t < oldest) oldest = t;

		sum += curr->flux;
	}

	time_t duration = now-oldest;
	float avg = sum/duration*3600*24;

	return avg;
}
