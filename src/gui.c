#include <ncurses.h>
#include <panel.h>
#include <string.h>

#include "list.h"
#include "csv.h"


typedef struct {
	list entry_list;
	size_t selected;
	size_t anchor;
	int row, col;
} gui_data;

void pad_with_char(char *dest, const char *pad, size_t n) {
	for (size_t i = 0; i < n; i++) {
		strcat(dest, pad);
	}
}

void center_text(char *dest, const char *src, size_t width) {
	size_t str_width = strlen(src);
	if (str_width > width) {
		strncat(dest, src, width-3);
		pad_with_char(dest, ".", 3);
	}
	else {
		int whitespace_width = width-str_width;
		pad_with_char(dest, " ", whitespace_width/2);
		strcat(dest, src);
		pad_with_char(dest, " ", whitespace_width/2+whitespace_width%2);
	}
}

PANEL *create_table_panel(gui_data *data, int y, int x, int nrow, int ncol) {
	WINDOW *win = newwin(nrow, ncol, y, x);
	box(win, 0, 0);

	int date_width = 10;
	int flux_width = 16;
	int type_width = (ncol-2-date_width-flux_width-4)/2;
	int detail_width = ncol-6-date_width-flux_width-type_width;

	char line[ncol-2];
	line[0] = '\0';

	center_text(line, "date", date_width);
	strcat(line, "|");
	center_text(line, "flux", flux_width);
	strcat(line, "|");
	center_text(line, "type", type_width);
	strcat(line, "|");
	center_text(line, "detail", detail_width);

	wattrset(win, A_UNDERLINE);
	mvwprintw(win, 1, 1, "%s", line);
	wstandend(win);

	for (int i = 2; i < nrow-1; i++) {
		line[0] = '\0';
		
		size_t index = data->anchor+i-2;
		if (index >= data->entry_list.len) break;
		entry *entr = list_get(&data->entry_list, index);

		char date[32] = "";
		date_from_time(entr->date, date);
		char flux[32] = "";
		sprintf(flux, "%6.2f eur", entr->flux);

		center_text(line, date, date_width);
		strcat(line, "|");
		center_text(line, flux, flux_width);
		strcat(line, "|");
		center_text(line, entr->type, type_width);
		strcat(line, "|");
		center_text(line, entr->detail, detail_width);

		mvwprintw(win, i, 1, "%s", line);
	}

	PANEL *panel = new_panel(win);
	return panel;
}

bool handle_input(gui_data *data, int c) {
	switch (c) {
		case 27:
			return false;
			break;
	}
	return true;
}

void create_color_pairs() {
	init_pair(0, COLOR_WHITE, COLOR_BLACK);
}

void run_gui() {
	gui_data data = { 0 };
	list_new(&data.entry_list, sizeof(entry));
	read_from_csv(&data.entry_list);

	initscr();
	cbreak();
	noecho();

	start_color();
	create_color_pairs();

	bool run = true;
	while (run) {
		int row, col;
		getmaxyx(stdscr, row, col);
		data.row = row;
		data.col = col;

		PANEL *table = create_table_panel(&data, 1, 0, row-1, col);
		update_panels();
		doupdate();
		refresh();

		int c = getch();
		run = handle_input(&data, c);
	}
	endwin();

	list_destroy(&data.entry_list);
}
