#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

#include "fin.h"
#include "list.h"


void get_data_file_path(char *directory, char *full_path) {
	char *home_path = getenv("HOME");
	if (!home_path) home_path = "~";

	char path[256] = "";
	strcat(path, home_path);
	strcat(path, "/.fintui");
	if (directory) strcpy(directory, path);

	strcat(path, "/data.csv");
	if (full_path) strcpy(full_path, path);
}

void setup_data_files() {
	char path[256] = "";
	char dir[256] = "";

	get_data_file_path(dir, path);

	int err = mkdir(dir, 0755);
	FILE *file = fopen(path, "w+");
	// fwrite("", sizeof(char), 1, file);	
	fclose(file);
}

FILE *open_fin_data_file_aux(const char *mode, int depth) {
	char path[256];
	get_data_file_path(NULL, path);
	FILE *file = fopen(path, mode);
	if (!file && depth < 2) {
		setup_data_files();
		file = open_fin_data_file_aux(mode, depth+1);
	} else if (depth > 2) file = NULL;
	return file;
}

FILE *open_fin_data_file(const char *mode) {
	return open_fin_data_file_aux(mode, 0);
}

void date_from_time(time_t time, char *out) {
	struct tm *t = localtime(&time);
	out[0] = '\0';
	sprintf(out, "%02d/%02d/%02d", t->tm_mday, t->tm_mon, t->tm_year-100);
}

time_t time_from_date(const char *date) {
	int dd, mm, yy;
	int res = sscanf(date, "%02d/%02d/%02d", &dd, &mm, &yy);
	if (res < 6) {
		fprintf(stderr, "something sus in the parsing...\n");
	}

	struct tm tp = { 0 };
	tp.tm_mday = dd;
	tp.tm_mon = mm;
	tp.tm_year = yy+100;

	return timegm(&tp);
}

size_t entry_to_string(const entry_t *entry, char sep, char *output) {
	struct tm *t = localtime(&entry->date);

	output[0] = '\0';
	sprintf(
		output,
		"%02d/%02d/%02d%c%.2f%c%s%c%s",
		t->tm_mday, t->tm_mon, t->tm_year-100, sep,
		entry->flux, sep,
		entry->type, sep,
		entry->detail
	);

	return strlen(output);
}

int write_to_csv(const list_t *entries) {
	FILE *file = open_fin_data_file("w");
	// fclose(file);
	//
	// file = open_fin_data_file("a");

	for (size_t i = 0; i < entries->len; i++) {
		char out[256] = "";
		entry_t *entr = list_get(entries, i);
		size_t res = entry_to_string(entr, ',', out);
		fwrite(out, sizeof(char), res, file);
		if (i < entries->len-1)
			fwrite("\n", sizeof(char), 1, file);
	}
	
	fclose(file);
	return 0;
}

int read_from_csv(list_t *entries) {
	FILE *file = open_fin_data_file("r");
	list_clear(entries);

	char buff[256] = "";
	char *line = buff;
	size_t len;
	while (getline(&line, &len, file) != -1) {
		entry_t entr = { 0 };
		int mm, dd, yy;

		int res = sscanf(line, "%02d/%02d/%02d,%f,%[^,],%s", &dd, &mm, &yy, &entr.flux, entr.type, entr.detail);
		if (res < 6) {
			fprintf(stderr, "something sus in the parsing...\n");
		}

		struct tm tp = { 0 };
		tp.tm_mday = dd;
		tp.tm_mon = mm-1;
		tp.tm_year = yy+100;
		entr.date = timegm(&tp);

		list_add(entries, &entr);
	}

	fclose(file);

	return 0;
}
