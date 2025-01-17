BUILD_DIR=build

.PHONY: all clean distclean

all: 
	mkdir -p $(BUILD_DIR)
	cd $(BUILD_DIR) && cmake .. && make

clean:
	rm -rf $(BUILD_DIR)/*

distclean: clean
	rmdir $(BUILD_DIR)

