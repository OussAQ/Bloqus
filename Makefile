BUILD_DIR=build

BUILD_GAME_OPT=BUILD_BLOQUS_GAME
BUILD_GAME_TEST_OPT=BUILD_BLOQUS_GAME_TESTS
BUILD_ARENA_OPT=BUILD_BLOQUS_ARENA
BUILD_TOURN_OPT=BUILD_TOURNAMENT_MANAGER

.PHONY: all bloqus bloqus_tests arena tournament clean distclean

all: arena

# Doomed to disappear but left for testing purposes
bloqus:
	mkdir -p $(BUILD_DIR)
	cd $(BUILD_DIR) && cmake -D $(BUILD_GAME_OPT)=ON -D $(BUILD_GAME_TEST_OPT)=OFF -D $(BUILD_ARENA_OPT)=OFF -D $(BUILD_TOURN_OPT)=OFF .. && make

bloqus_tests:
	mkdir -p $(BUILD_DIR)
	cd $(BUILD_DIR) && cmake -D $(BUILD_GAME_OPT)=OFF -D $(BUILD_GAME_TEST_OPT)=ON -D $(BUILD_ARENA_OPT)=OFF -D $(BUILD_TOURN_OPT)=OFF .. && make

arena:
	mkdir -p $(BUILD_DIR)
	cd $(BUILD_DIR) && cmake -D $(BUILD_GAME_OPT)=OFF -D $(BUILD_GAME_TEST_OPT)=OFF -D $(BUILD_ARENA_OPT)=ON -D $(BUILD_TOURN_OPT)=OFF .. && make

tournament:
	mkdir -p $(BUILD_DIR)
	cd $(BUILD_DIR) && cmake -D $(BUILD_GAME_OPT)=OFF -D $(BUILD_GAME_TEST_OPT)=OFF -D $(BUILD_ARENA_OPT)=OFF -D $(BUILD_TOURN_OPT)=ON .. && make

clean:
	rm -rf $(BUILD_DIR)/*

distclean: clean
	rmdir $(BUILD_DIR)