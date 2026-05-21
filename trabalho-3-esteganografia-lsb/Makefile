all:
	g++ -ggdb -Werror -pg -Wextra -std=gnu++11 -Wno-unused-result -march=x86-64 -Wpedantic -Wall \
	$(shell pkg-config --cflags opencv4) vinicius_mariano_t3_b2_esteganografia.cpp \
	-o vinicius_mariano_t3_b2_esteganografia \
	$(shell pkg-config --libs opencv4)

clean:
	rm -vf vinicius_mariano_t3_b2_esteganografia
