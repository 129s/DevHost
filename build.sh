mkdir -p build
cc -O2 -Wall -Wextra -rdynamic -Iinclude host.c -lSDL3 -ltcc -ldl -lm -o build/host
