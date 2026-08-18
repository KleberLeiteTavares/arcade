CROSS = riscv64-elf-

CC = $(CROSS)gcc
OBJCOPY = $(CROSS)objcopy

CFLAGS = -march=rv32i -mabi=ilp32 -nostdlib -ffreestanding

all: firmware.bin rom.bin

# =========================
# Firmware
# =========================

firmware.elf: firmware.o
	$(CC) $(CFLAGS) -T firmware.ld -o $@ $^

firmware.bin: firmware.elf
	$(OBJCOPY) -O binary $< $@

firmware.o: firmware.s
	$(CC) $(CFLAGS) -c $< -o $@


# =========================
# ROM
# =========================
rom.elf: rom.o
	$(CC) $(CFLAGS) -T rom.ld -o $@ $^

rom.bin: rom.elf
	$(OBJCOPY) -O binary $< $@

rom.o: rom.s
	$(CC) $(CFLAGS) -c $< -o $@


# =========================
clean:
	rm -f *.o *.elf *.bin