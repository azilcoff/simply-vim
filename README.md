# simply-vim

_simply-vim_ a GUI text editor with [Vim](https://www.vim.org/) keybindings and the addition of a command palette.


## Configuration

Configuration is still in development but will be in the INI format.

## Building from Source

simply-vim's Makefile is designed for a Linux or Unix-like system, to build the project, the following components are required:

* [GCC](https://gcc.gnu.org/) (For compiling for Linux)
* [Mingw-w64](https://www.mingw-w64.org/) Compiler (For compiling for Windows)
* [Make](https://www.gnu.org/software/make/manual/make.html) (To build the project using the Makefile)

## Additional Info

### Libraries Used

All libraries used in the project are statically linked to the executable and doesn't rely on external shared libraries other than the system core library, the external libraries used in the project are the following

* [SDL3](https://www.libsdl.org/)
* [inih](https://github.com/benhoyt/inih/tree/master)

### Officially Supported Platforms

simply-vim is currently designed to work on the following platforms:

* Linux (64-bit)
* Windows 11 / Windows 10 (64-bit)

### About

This is a passion project which came of the idea of combining the native application performance and [Vim](https://www.vim.org/) keybindings by default and the **simplicity** of having a command palette (inspired by [VSCode](https://code.visualstudio.com/)'s command palette) to do multiple operations without memorizing complex keybinding.

### Current State

simply-vim is still at early development stages and considered not usuable at its current state.