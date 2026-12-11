all: windows linux

linux:
	mkdir -p bin
	gcc src/main.c src/config-parser.c -o bin/simply-vim -Wall -Wextra -Wno-unused-parameter -Iinclude -Llib/linux -lSDL3 -lSDL3_ttf -lm
windows:
	mkdir -p bin
	x86_64-w64-mingw32-gcc src/main.c src/config-parser.c -o bin/simply-vim.exe -Wall -Wextra -Wno-unused-parameter -Iinclude -static -Llib/windows -lSDL3 -lSDL3_ttf -lm -lkernel32 -luser32 -lgdi32 -lwinmm -limm32 -lole32 -loleaut32 -lversion -luuid -ladvapi32 -lsetupapi -lcfgmgr32 -lshell32 -lrpcrt4
clean:
	rm -rf bin/simply-vim bin/simply-vim.exe
