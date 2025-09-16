#include <ncurses.h>
#include <panel.h>
#include <string.h>

#include "list.h"
#include "csv.h"


typedef enum {
	LIST,
	FIN,
	MENU_COUNT
} menu_t;

typedef enum {
	DEFAULT,
	EDIT_ENTRY,
	INPUT_TYPE_COUNT
} input_type_t;

const char* menu_labels[] = { "TABLE", "ANALYSIS" };

typedef struct {
	list_t entry_list;
	size_t selected;
	size_t anchor;
	int row, col;
	menu_t menu;
	entry_filter_t filter;
	input_type_t input_mode;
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

void ungetstr(const char *str) {
	size_t len = strlen(str);
	fprintf(stderr, "%ld\n", len);
	for (size_t i = len-1; i < len; i--) {
		ungetch(str[i]);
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

	int selected_row;
	int boost = 0;
	for (int i = 2; i < nrow-1; i++) {
		line[0] = '\0';
		
		size_t index = data->entry_list.len-1-(data->anchor+i+boost-2);
		if (index >= data->entry_list.len) break;
		entry_t *entr = list_get(&data->entry_list, index);
		if (filter_entry(&data->filter, entr)) {
			i -= 1;
			boost += 1;
			continue;
		}
		if (index == data->selected){
			wattrset(win, A_STANDOUT);
			selected_row = i;
		}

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
		wstandend(win);
	}

	if (data->input_mode == EDIT_ENTRY) {
		echo();
		curs_set(1);
		// wattrset(win, A_STANDOUT);

		entry_t *entry = list_get(&data->entry_list, data->selected);
		int col = 1;
		int err;
		char in[256] = "";

		date_from_time(entry->date, in);
		ungetstr(in);
		in[0] = 0;
		pad_with_char(in, " ", date_width);
		err = mvwprintw(win, selected_row, col, "%s", in);
		err = mvwgetnstr(win, selected_row, col, in, date_width);
		entry->date = time_from_date(in);
		col += date_width+1;

		sprintf(in, "%.2f", entry->flux);
		ungetstr(in);
		in[0] = 0;
		pad_with_char(in, " ", flux_width);
		err = mvwprintw(win, selected_row, col, "%s", in);
		err = mvwgetnstr(win, selected_row, col, in, flux_width);
		entry->flux = atof(in);
		col += flux_width+1;

		ungetstr(entry->type);
		in[0] = 0;
		pad_with_char(in, " ", type_width);
		err = mvwprintw(win, selected_row, col, "%s", in);
		err = mvwgetnstr(win, selected_row, col, entry->type, sizeof(entry->type));
		col += type_width+1;

		ungetstr(entry->detail);
		in[0] = 0;
		pad_with_char(in, " ", detail_width);
		err = mvwprintw(win, selected_row, col, "%s", in);
		err = mvwgetnstr(win, selected_row, col, entry->detail, sizeof(entry->detail));

		data->input_mode = DEFAULT;
		noecho();
		curs_set(0);
		wstandend(win);
		ungetch(' ');
	}

	PANEL *panel = new_panel(win);
	return panel;
}

PANEL *create_anal_panel(gui_data *data, int y, int x, int nrow, int ncol) {
	WINDOW *win = newwin(nrow, ncol, y, x);
	box(win, 0, 0);

	anal_res_t res;
	get_flux_per_day(&data->entry_list, &data->filter, &res);

	mvwprintw(win, 1, 1, "%-5s%5s\t%8.2f eur", "Per", "day", res.per_day);
	mvwprintw(win, 2, 1, "%-5s%5s\t%8.2f eur", "Per", "week", res.per_week);
	mvwprintw(win, 3, 1, "%-5s%5s\t%8.2f eur", "Per", "month", res.per_month);
	mvwprintw(win, 4, 1, "%10s\t%8.2f eur", "Total", res.total_flux);

	PANEL *panel = new_panel(win);
	return panel;
}

PANEL *create_menu_header(gui_data *data, int y, int x, int nrow, int ncol) {
	WINDOW *win = newwin(nrow, ncol, y, x);

	for (int i = 0; i < MENU_COUNT; i++) {
		int width = ncol/MENU_COUNT;
		char label[width];
		label[0] = 0;
		center_text(label, menu_labels[i], width);
		if (data->menu == i) wattrset(win, A_STANDOUT);
		mvwprintw(win, 0, width*i, "%s", label);
		wstandend(win);
	}
	
	PANEL *panel = new_panel(win);
	return panel;
}

void popup_text(gui_data *data, const char *str) {
	int nrow = 3;
	size_t len = strlen(str);
	int ncol = data->col < len+2? data->col: len+2;
	int y = data->row/2-1;
	int x = (data->col-len)/2;
	WINDOW *win = newwin(nrow, ncol, y, x);

	wattrset(win, A_STANDOUT);
	box(win, 0, 0);
	mvwprintw(win, 1, 1, "%s", str);
	wstandend(win);

	PANEL *panel = new_panel(win);
	update_panels();
	doupdate();
	refresh();

	getch();
	del_panel(panel);
}

void popup_filter_panel(gui_data *data, int y, int x, int nrow, int ncol) {
	WINDOW *win = newwin(nrow, ncol, y, x);
	box(win, 0, 0);

	mvwprintw(win, 1, 1, "Filter by type?\t(t)");
	mvwprintw(win, 2, 1, "Filter by detail?\t(d)");
	mvwprintw(win, 3, 1, "Filter by both?\t(default)");

	PANEL *panel = new_panel(win);
	update_panels();
	doupdate();
	refresh();

	entry_t *selected = list_get(&data->entry_list,	data->selected);
	strcpy(data->filter.type_filter, selected->type);
	strcpy(data->filter.detail_filter, selected->detail);
	
	int ans = getch();
	if (ans == 't') data->filter.detail_filter[0] = 0;
	else if (ans == 'd') data->filter.type_filter[0] = 0;

	del_panel(panel);
}

bool handle_input(gui_data *data, int c) {
	int err;
	switch (c) {
		case 27:
			return false;
			break;
		case '1':
			data->menu = LIST;
			break;
		case '2':
			data->menu = FIN;
			break;
		case '\t':
			data->menu = (data->menu+1)%MENU_COUNT;
			break;
		case 'a': {
			entry_t empty = { 0 };
			time(&empty.date);
			list_add(&data->entry_list, &empty);
			data->input_mode = EDIT_ENTRY;
			data->selected = data->entry_list.len-1;
			break;
		}
		case 'e':
			data->input_mode = EDIT_ENTRY;
			break;
		case 'd':
			list_remove_at(&data->entry_list, data->selected);
			break;
		case 'j':
			data->selected = (data->selected-1)%data->entry_list.len;
			break;
		case 'k':
			data->selected = (data->selected+1)%data->entry_list.len;
			break;
		case 's':
			err = write_to_csv(&data->entry_list);
			if (!err) popup_text(data, "Data Saved!");
			break;
		case 'r':
			data->filter.type_filter[0] = 0;
			data->filter.detail_filter[0] = 0;
			break;
		case 'f':
			popup_filter_panel(
				data,
				data->row/8, data->col/8,
				data->row/4*3, data->col/4*3
			);
			break;
	}
	return true;
}

void create_color_pairs() {
	init_pair(0, COLOR_WHITE, COLOR_BLACK);
}

void adjust_selection(gui_data *data) {
	size_t last_valid = 0;
	for (size_t i = data->entry_list.len-1; i < data->entry_list.len; i--) {
		entry_t *entry = list_get(&data->entry_list, i);
		if (filter_entry(&data->filter, entry)) {
			i -= 1;
			continue;
		}
		if (i > data->selected) {
			last_valid = i;
		}
		if (i <= data->selected) {
			last_valid = i;
			break;
		}
	}
	data->selected = last_valid;
}

void run_gui() {
	gui_data data = { 0 };
	list_new(&data.entry_list, sizeof(entry_t));
	read_from_csv(&data.entry_list);
	data.menu = LIST;
	data.selected = data.entry_list.len-1;

	initscr();
	cbreak();
	noecho();
	curs_set(0);

	start_color();
	create_color_pairs();

	bool run = true;
	while (run) {
		int row, col;
		getmaxyx(stdscr, row, col);
		data.row = row;
		data.col = col;

		adjust_selection(&data);
		PANEL *header = create_menu_header(&data, 0, 0, 1, col);
		PANEL *table = create_table_panel(&data, 1, 0, row-1, col);
		PANEL *anal = create_anal_panel(&data, 1, 0, row-1, col);

		switch (data.menu) {
			case LIST:
				top_panel(table);
				break;
			case FIN:
				top_panel(anal);
				break;
			default:
				break;
		}

		update_panels();
		doupdate();
		refresh();

		int c = getch();
		run = handle_input(&data, c);
	}
	endwin();

	list_destroy(&data.entry_list);
}
