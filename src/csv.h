#ifndef _CSV_H
#define _CSV_H

#include <stdio.h>
#include "fin.h"
#include "list.h"
#include <time.h>

FILE *open_fin_data_file(const char*);
int write_to_csv(const list_t*);
int read_from_csv(list_t*);

void date_from_time(time_t, char *);
time_t time_from_date(const char *);

#endif
