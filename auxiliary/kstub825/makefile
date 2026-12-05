# Makefile for GNU C Compiler (MinGW)
CXX = g++
RCC = windres
DEF = kstub825.def
BIN = ..\..\output-i386\Release\Kstub825.dll
LIBS = -nostdlib -lkernel32 -luser32
LDFLAGS = -s -shared -Wl,--enable-stdcall-fixup -e _DllMain@12
CXXFLAGS = -Os -Wall

all : $(BIN)

$(BIN) : kstub825.o
	$(CXX) $(LDFLAGS) -o $(BIN) kstub825.o $(DEF) $(LIBS)

.cpp.o :
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean :
	-rm -f *.o
