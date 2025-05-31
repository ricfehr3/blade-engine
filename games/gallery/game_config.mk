GAME_RELATIVE_DIR := games/gallery
GRAPHICS := $(GAME_RELATIVE_DIR)/graphics

GAMEDIRS    := $(GAME_RELATIVE_DIR)                           \
               $(GAME_RELATIVE_DIR)/levels/about              \
               $(GAME_RELATIVE_DIR)/levels/intro              \
               $(GAME_RELATIVE_DIR)/levels/options            \
               $(GAME_RELATIVE_DIR)/levels/presenting         \
               $(GAME_RELATIVE_DIR)/levels/menuscreen         \
               $(GAME_RELATIVE_DIR)/levels/callbacks          \
               $(GAME_RELATIVE_DIR)/entity                    \
               $(GAME_RELATIVE_DIR)/entity/buttons            \
               $(GAME_RELATIVE_DIR)/entity/buttons/generic    \
               $(GAME_RELATIVE_DIR)/events                    \
               $(GAME_RELATIVE_DIR)/audio                     \

CFLAGS += -DBL_ASSETS_FILE='"gallery.h"'
