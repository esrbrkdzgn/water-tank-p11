water_tank: main.c input.c analysis.c control.c report.c \
	common.h input.h analysis.h control.h report.h
	gcc -Wall -Wextra -std=c99 main.c input.c analysis.c control.c report.c -o water_tank

clean:
	rm -f water_tank water_tank.exe test_input test_input.exe
