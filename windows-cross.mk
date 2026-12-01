#############################################################################################################################
# Makefile configuration for a Windows cross-build on a generic UNIX-like OS (GNU/Linux, BSD, Solaris, etc.) or Cygwin host #
#############################################################################################################################

# the version of strip from binutils, uncomment to use
STRIP = i486-w64-mingw32-strip
# the compiler to use for making the object files
CC = i486-w64-mingw32-cc
# the compiler to use for linking everything together
CCLD = $(CC)
# Backend to use (it's a no-brainer here, Win32 is not fragmented)
BACKEND = WINDOWS
# flags to use with $(CC)
CFLAGS = -g -O2 -pipe
# flags to use with $(CCLD)
LDFLAGS =
# output file name
OUTFILE = game.exe
# additional parameter(s) for the compiler to find backend header files
INCLUDES = 
# additional parameter(s) for the linker to link against backend libraries
LIBS = 
