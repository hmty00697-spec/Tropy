
TOOLCHAIN := $(OO_PS4_TOOLCHAIN)
CXX := clang++
LD := ld.lld

TARGET := eboot.bin
BUILD := build

CXXFLAGS := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -c -isysroot $(TOOLCHAIN) -isystem $(TOOLCHAIN)/include -isystem $(TOOLCHAIN)/include/c++/v1

LDFLAGS := -m elf_x86_64 -pie --script $(TOOLCHAIN)/link.x --eh-frame-hdr -L$(TOOLCHAIN)/lib -lc -lkernel -lc++ -lSceVideoOut -lScePad -lSceUserService -lSceSaveData $(TOOLCHAIN)/lib/crt1.o

all: $(TARGET)

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/main.o: main.cpp graphics.h save.h trophies.h | $(BUILD)
	$(CXX) $(CXXFLAGS) -o $@ main.cpp

$(BUILD)/graphics.o: graphics.cpp graphics.h | $(BUILD)
	$(CXX) $(CXXFLAGS) -o $@ graphics.cpp

$(BUILD)/save.o: save.cpp save.h | $(BUILD)
	$(CXX) $(CXXFLAGS) -o $@ save.cpp

$(TARGET): $(BUILD)/main.o $(BUILD)/graphics.o $(BUILD)/save.o
	$(LD) $^ -o $(BUILD)/game.elf $(LDFLAGS)
	$(TOOLCHAIN)/bin/linux/create-fself -in=$(BUILD)/game.elf -out=$(BUILD)/game.oelf --eboot "$(TARGET)" --paid 0x3800000000000011

clean:
	rm -rf $(BUILD) $(TARGET)

.PHONY: all clean
