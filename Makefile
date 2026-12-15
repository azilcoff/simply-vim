all: test

CFLAGS_ALL = -Wall -Wextra -Wno-unused-parameter -Iinclude -lSDL3 -lSDL3_ttf -lini -DINI_HANDLER_LINENO -lm
CFLAGS_LINUX = -Llib/linux `pkg-config --libs fontconfig`
CFLAGS_WINDOWS = -Llib/windows -lkernel32 -luser32 -lgdi32 -lwinmm -limm32 -lole32 -loleaut32 -lversion -luuid -ladvapi32 -lsetupapi -lcfgmgr32 -lshell32 -lrpcrt4 -static

SOURCE_FILES = `ls -d src/*`

test: linux-test windows-test

linux-test:
	mkdir -p bin
	mkdir -p bin/test
	gcc ${SOURCE_FILES} -o bin/test/simply-vim ${CFLAGS_ALL} ${CFLAGS_LINUX}
windows-test:
	mkdir -p bin
	mkdir -p bin/test
	x86_64-w64-mingw32-gcc ${SOURCE_FILES} -o bin/test/simply-vim.exe ${CFLAGS_ALL} ${CFLAGS_WINDOWS}

release: linux-release windows-release

linux-release:
	mkdir -p bin
	mkdir -p bin/release
	gcc ${SOURCE_FILES} -o bin/release/simply-vim ${CFLAGS_ALL} ${CFLAGS_LINUX} -O3

windows-release:
	mkdir -p bin
	mkdir -p bin/release
	x86_64-w64-mingw32-gcc ${SOURCE_FILES} -o bin/release/simply-vim.exe ${CFLAGS_ALL} ${CFLAGS_WINDOWS} -O3

clean:
	rm -rf bin/{release, test}/*
