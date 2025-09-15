#ifndef _CSV_H
#define _CSV_H

#include <stdio.h>
#include "fin.h"
#include "list.h"
#include <time.h>

FILE *open_fin_data_file(const char*);
int write_to_csv(const list*, size_t);
int read_from_csv(list*);

void date_from_time(time_t, char *);

#endif
