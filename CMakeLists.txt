cmake_minimum_required(VERSION 3.0)
project(fintui)

add_executable(main
	src/main.c
	src/gui.c
	src/fin.c
	src/csv.c
	src/list.c
)
target_link_libraries(main -lncurses -lpanel -lmenu)
