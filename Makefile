TOOLCHAIN := $(OO_PS4_TOOLCHAIN)
CXX := clang++
LD := ld.lld

TARGET := eboot.bin
BUILD := build

CXXFLAGS := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -c \\
            -isysroot $(TOOLCHAIN) -isystem $(TOOLCHAIN)/include \\
            -isystem $(TOOLCHAIN)/include/c++/v1

LDFLAGS := -m elf_x86_64 -pie --script $(TOOLCHAIN)/link.x \\
           --eh-frame-hdr -L$(TOOLCHAIN)/lib -lc -lkernel -lc++ \\
           $(TOOLCHAIN)/lib/crt1.o

all: $(TARGET)

$(BUILD):
\tmkdir -p $(BUILD)

$(BUILD)/main.o: main.cpp | $(BUILD)
\t$(CXX) $(CXXFLAGS) -o $@ $<

$(TARGET): $(BUILD)/main.o
\t$(LD) $^ -o $(BUILD)/game.elf $(LDFLAGS)
\t$(TOOLCHAIN)/bin/linux/create-fself -in=$(BUILD)/game.elf -out=$(BUILD)/game.oelf --eboot "$(TARGET)" --paid 0x3800000000000011

clean:
\trm -rf $(BUILD) $(TARGET)

.PHONY: all clean
