CXX = g++
WIN_CXX = x86_64-w64-mingw32-g++
MAC_CXX = clang++
CXXFLAGS = -O3 -std=c++17 -I./include -Wall

TARGET = main
WIN_TARGET = main.exe
MAC_TARGET = main_mac
SOURCES = $(wildcard *.cpp)

LIBS_LINUX = -L./lib/linux -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
LIBS_WIN = -L./lib/windows -lraylib -lopengl32 -lgdi32 -lwinmm -static
LIBS_MAC = -L./lib/macos/ -lraylib -framework CoreVideo -framework Cocoa -framework OpenGL -framework IOKit -lm

all: $(TARGET)

build-all: all windows mac

$(TARGET): $(SOURCES)
	$(CXX) $(SOURCES) $(CXXFLAGS) $(LIBS_LINUX) -o $(TARGET)

windows: $(SOURCES)
	$(WIN_CXX) $(SOURCES) $(CXXFLAGS) $(LIBS_WIN) -o $(WIN_TARGET)

mac: $(SOURCES)
	$(MAC_CXX) $(SOURCES) $(CXXFLAGS) $(LIBS_MAC) -o $(MAC_TARGET)

clean:
	rm -f $(TARGET) $(WIN_TARGET) $(MAC_TARGET)
