GAME_RELATIVE_DIR := games/pong
GRAPHICS := $(GAME_RELATIVE_DIR)/graphics

GAMEDIRS    := $(GAME_RELATIVE_DIR)                           \
               $(GAME_RELATIVE_DIR)/audio                     \
               $(GAME_RELATIVE_DIR)/entity                    \
               $(GAME_RELATIVE_DIR)/events                    \
               $(GAME_RELATIVE_DIR)/levels/0                  \
               $(GAME_RELATIVE_DIR)/levels/1                  \

CFLAGS += -DBL_ASSETS_FILE='"pong.h"'
