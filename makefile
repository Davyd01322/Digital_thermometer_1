CHAIN = arm-none-eabi
CFLAGS = -std=c99 -Wall -mfpu=neon -mhard-float -mcpu=cortex-a8
AFLAGS = -mfpu=neon
IPATH = -Iinc
SRC = src/
OBJ = obj/
INC = inc/
BIN = bin/

all: app

app: start.o cmper.o controlmodule.o gpio.o i2c.o intc.o main.o rtc.o uart.o watchdog.o
	$(CHAIN)-ld $(OBJ)start.o $(OBJ)cmper.o $(OBJ)controlmodule.o $(OBJ)gpio.o $(OBJ)i2c.o $(OBJ)intc.o $(OBJ)main.o $(OBJ)rtc.o $(OBJ)uart.o $(OBJ)watchdog.o -T $(SRC)memmap.ld -o $(OBJ)main.elf
	$(CHAIN)-objcopy $(OBJ)main.elf $(BIN)spl.boot -O binary
	sudo cp $(BIN)spl.boot /srv/tftp/main.bin

start.o: $(SRC)start.s
	$(CHAIN)-as $(AFLAGS) $(SRC)start.s -o $(OBJ)start.o

cmper.o: $(SRC)cmper.c
	$(CHAIN)-gcc $(IPATH) $(CFLAGS) -c $(SRC)cmper.c -o $(OBJ)cmper.o

controlmodule.o: $(SRC)controlmodule.c
	$(CHAIN)-gcc $(IPATH) $(CFLAGS) -c $(SRC)controlmodule.c -o $(OBJ)controlmodule.o

gpio.o:	$(SRC)gpio.c
	$(CHAIN)-gcc $(IPATH) $(CFLAGS) -c $(SRC)gpio.c -o $(OBJ)gpio.o

i2c.o: $(SRC)i2c.c
	$(CHAIN)-gcc $(IPATH) $(CFLAGS) -c $(SRC)i2c.c -o $(OBJ)i2c.o

intc.o: $(SRC)intc.c
	$(CHAIN)-gcc $(IPATH) $(CFLAGS) -c $(SRC)intc.c -o $(OBJ)intc.o

main.o: $(SRC)main.c
	$(CHAIN)-gcc $(IPATH) $(CFLAGS) -c $(SRC)main.c -o $(OBJ)main.o

rtc.o:	$(SRC)rtc.c
	$(CHAIN)-gcc $(IPATH) $(CFLAGS) -c $(SRC)rtc.c -o $(OBJ)rtc.o

uart.o: $(SRC)uart.c
	$(CHAIN)-gcc $(IPATH) $(CFLAGS) -c $(SRC)uart.c -o $(OBJ)uart.o

watchdog.o: $(SRC)watchdog.c
	$(CHAIN)-gcc $(IPATH) $(CFLAGS) -c $(SRC)watchdog.c -o $(OBJ)watchdog.o
	
clean:
	rm -rf $(OBJ)*.o
	rm -rf $(OBJ)*.elf
	rm -rf $(BIN)*.boot
	
dump:
	$(CHAIN)-objdump -D $(OBJ)main.elf
