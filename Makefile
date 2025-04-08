##
## EPITECH PROJECT, 2025
## arcade
## File description:
## Makefile
##

# ===== CONFIGURATION =====
CC       = g++
CFLAGS   = -W -Wall -Wextra -fPIC -std=c++17
LDFLAGS  = -ldl -lncursesw
RM       = rm -f
MKDIR    = mkdir -p
NAME     = arcade

# ===== PATHS =====
SRC_DIR   = core
CORE_DIR  = core
GAMES_DIR = games
GRAPH_DIR = graphical
INC_DIR   = include
LIB_DIR   = lib

# ===== SOURCES =====
SRC_MAIN  = test_main.cpp
SRC_CORE  = $(CORE_DIR)/Core.cpp $(CORE_DIR)/DLLoader.cpp
SRC_NCURSE= $(GRAPH_DIR)/ncurse/NCurses.cpp
SRC_SNAKE = $(GAMES_DIR)/Snake.cpp
SRC_MINESWEEPER = $(GAMES_DIR)/Minesweeper.cpp

# ===== TARGETS =====
all: $(NAME) $(LIB_DIR)/libncurse.so $(LIB_DIR)/libminesweeper.so

$(NAME): $(SRC_MAIN) $(SRC_CORE)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

$(LIB_DIR)/libncurse.so: $(SRC_NCURSE)
	@$(MKDIR) $(LIB_DIR)
	$(CC) $(CFLAGS) -shared $< -o $@ $(LDFLAGS)

$(LIB_DIR)/libminesweeper.so: $(SRC_MINESWEEPER)
	@$(MKDIR) $(LIB_DIR)
	$(CC) $(CFLAGS) -shared $< -o $@

clean:
	$(RM) *.o

fclean: clean
	$(RM) $(NAME) $(LIB_DIR)/*.so
	@rmdir $(LIB_DIR) 2>/dev/null || true

re: fclean all

.PHONY: all clean fclean re