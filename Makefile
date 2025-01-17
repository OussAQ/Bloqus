BUILD_DIR=build

.PHONY: all clean

all: clean
	mkdir $(BUILD_DIR)
	cd $(BUILD_DIR)
	cmake ..
	make

clean:
	rm -rf $(BUILD_DIR)/*

