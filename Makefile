all: windows linux

CFLAGS_ALL = -Wall -Wextra -Wno-unused-parameter -Iinclude -lSDL3 -lSDL3_ttf -lm
CFLAGS_LINUX = -Llib/linux `pkg-config --libs fontconfig`

linux:
	mkdir -p bin
	mkdir -p bin/test
	gcc src/main.c src/config-loader.c -o bin/test/simply-vim ${CFLAGS_ALL} ${CFLAGS_LINUX}
windows:
	mkdir -p bin
	mkdir -p bin/test
	x86_64-w64-mingw32-gcc src/main.c src/config-loader.c -o bin/test/simply-vim.exe -Wall -Wextra -Wno-unused-parameter -Iinclude -static -Llib/windows -lSDL3 -lSDL3_ttf -lm -lkernel32 -luser32 -lgdi32 -lwinmm -limm32 -lole32 -loleaut32 -lversion -luuid -ladvapi32 -lsetupapi -lcfgmgr32 -lshell32 -lrpcrt4

release: linux-release windows-release

linux-release:
	mkdir -p bin
	mkdir -p bin/release
	gcc src/main.c src/config-loader.c -o bin/release/simply-vim -Wall -Wextra -Wno-unused-parameter -Iinclude -Llib/linux -lSDL3 -lSDL3_ttf -lm -O3
windows-release:
	mkdir -p bin
	mkdir -p bin/release
	x86_64-w64-mingw32-gcc src/main.c src/config-loader.c -o bin/release/simply-vim.exe -Wall -Wextra -Wno-unused-parameter -Iinclude -static -Llib/windows -lSDL3 -lSDL3_ttf -lm -lkernel32 -luser32 -lgdi32 -lwinmm -limm32 -lole32 -loleaut32 -lversion -luuid -ladvapi32 -lsetupapi -lcfgmgr32 -lshell32 -lrpcrt4 -O3
clean:
	rm -rf bin
