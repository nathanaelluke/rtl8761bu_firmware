.PHONY: firmware format clean

firmware:
	$(MAKE) -C firmware all

format:
	clang-format -i firmware/include/*.h firmware/src/*.c

clean:
	$(MAKE) -C firmware clean
