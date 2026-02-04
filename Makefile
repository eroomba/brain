all: myprog
myprog: main.c
	gcc main.c helpers.c brain.c brui.c -o ../brain.exe -L lib/ -I include/ -lraylib -lopengl32 -lgdi32 -lwinmm
	../brain.exe
